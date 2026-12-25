#include "common.h"
#include <memory>
#include <strings.h>
#include "json/ArduinoJson.h"
#include "fat/File.h"
#include "GameLibraryService.h"

#define FAVORITES_JSON_PATH     "/_pico/favorites.json"
#define RECENTS_JSON_PATH       "/_pico/recents.json"
#define LIBRARY_JSON_CAPACITY   8192

void GameLibraryService::Load()
{
    if (_loaded)
        return;

    LoadPathList(FAVORITES_JSON_PATH, _favorites.data(), MaxFavorites, _favoriteCount);
    LoadPathList(RECENTS_JSON_PATH, _recents.data(), MaxRecents, _recentCount);
    _loaded = true;
}

bool GameLibraryService::IsFavorite(const char* fullPath) const
{
    if (!fullPath || fullPath[0] == '\0')
        return false;

    for (u32 i = 0; i < _favoriteCount; i++)
    {
        if (!strcasecmp(_favorites[i].GetString(), fullPath))
            return true;
    }
    return false;
}

bool GameLibraryService::ToggleFavoriteInMemory(const char* fullPath)
{
    if (!fullPath || fullPath[0] == '\0')
        return false;

    for (u32 i = 0; i < _favoriteCount; i++)
    {
        if (!strcasecmp(_favorites[i].GetString(), fullPath))
        {
            for (u32 j = i; j + 1 < _favoriteCount; j++)
            {
                _favorites[j] = _favorites[j + 1];
            }
            _favoriteCount--;
            return false;
        }
    }

    if (_favoriteCount < MaxFavorites)
    {
        _favorites[_favoriteCount++] = fullPath;
        return true;
    }
    return false;
}

std::unique_ptr<String<char, 256>[]> GameLibraryService::SnapshotFavorites(u32& outCount) const
{
    outCount = _favoriteCount;
    if (outCount == 0)
        return nullptr;
    auto snapshot = std::make_unique<String<char, 256>[]>(outCount);
    for (u32 i = 0; i < outCount; i++)
    {
        snapshot[i] = _favorites[i];
    }
    return snapshot;
}

void GameLibraryService::SaveFavoritesSnapshot(const String<char, 256>* paths, u32 count)
{
    SavePathList(FAVORITES_JSON_PATH, paths, count);
}

bool GameLibraryService::ToggleFavorite(const char* fullPath)
{
    bool added = ToggleFavoriteInMemory(fullPath);
    SavePathList(FAVORITES_JSON_PATH, _favorites.data(), _favoriteCount);
    return added;
}

void GameLibraryService::RecordRecent(const char* fullPath)
{
    if (!fullPath || fullPath[0] == '\0')
        return;

    // Remove existing duplicate if already present
    u32 existingIndex = _recentCount;
    for (u32 i = 0; i < _recentCount; i++)
    {
        if (!strcasecmp(_recents[i].GetString(), fullPath))
        {
            existingIndex = i;
            break;
        }
    }

    if (existingIndex == 0 && _recentCount > 0)
        return; // already most recent

    u32 shiftEnd = existingIndex < _recentCount
        ? existingIndex
        : (_recentCount < MaxRecents ? _recentCount : MaxRecents - 1);

    for (u32 i = shiftEnd; i > 0; i--)
    {
        _recents[i] = _recents[i - 1];
    }
    _recents[0] = fullPath;
    if (existingIndex == _recentCount && _recentCount < MaxRecents)
    {
        _recentCount++;
    }

    SavePathList(RECENTS_JSON_PATH, _recents.data(), _recentCount);
}

void GameLibraryService::LoadPathList(const char* jsonPath, String<char, 256>* dst, u32 maxCount, u32& outCount)
{
    outCount = 0;
    const auto file = std::make_unique<File>();
    if (file->Open(jsonPath, FA_READ | FA_OPEN_EXISTING) != FR_OK)
        return;

    u32 fileSize = file->GetSize();
    if (fileSize == 0 || fileSize > LIBRARY_JSON_CAPACITY)
        return;

    std::unique_ptr<u8[]> fileData(new(cache_align) u8[fileSize]);
    u32 bytesRead = 0;
    if (file->Read(fileData.get(), fileSize, bytesRead) != FR_OK)
        return;

    DynamicJsonDocument doc(LIBRARY_JSON_CAPACITY);
    if (deserializeJson(doc, fileData.get(), fileSize) != DeserializationError::Ok)
        return;

    JsonArrayConst arr = doc.as<JsonArrayConst>();
    if (arr.isNull())
        return;

    for (JsonVariantConst item : arr)
    {
        if (outCount >= maxCount)
            break;
        const char* str = item.as<const char*>();
        if (str && str[0] != '\0')
        {
            dst[outCount++] = str;
        }
    }
}

void GameLibraryService::SavePathList(const char* jsonPath, const String<char, 256>* src, u32 count)
{
    DynamicJsonDocument doc(LIBRARY_JSON_CAPACITY);
    JsonArray arr = doc.to<JsonArray>();
    for (u32 i = 0; i < count; i++)
    {
        arr.add(src[i].GetString());
    }

    u32 outputSize = measureJsonPretty(doc);
    std::unique_ptr<u8[]> fileData(new(cache_align) u8[outputSize]);
    serializeJsonPretty(doc, fileData.get(), outputSize);

    const auto file = std::make_unique<File>();
    if (file->Open(jsonPath, FA_WRITE | FA_CREATE_ALWAYS) != FR_OK)
    {
        LOG_ERROR("Couldn't open library file %s for writing\n", jsonPath);
        return;
    }

    u32 bytesWritten = 0;
    file->Write(fileData.get(), outputSize, bytesWritten);
}
