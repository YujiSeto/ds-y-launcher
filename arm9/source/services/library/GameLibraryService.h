#pragma once
#include <array>
#include <memory>
#include "core/String.h"

/// @brief Manages persistent Favorites (/_pico/favorites.json) and Recent Games (/_pico/recents.json).
class GameLibraryService
{
public:
    static constexpr u32 MaxFavorites = 32;
    static constexpr u32 MaxRecents = 16;

    void Load();

    bool IsFavorite(const char* fullPath) const;
    bool ToggleFavorite(const char* fullPath);
    bool ToggleFavoriteInMemory(const char* fullPath);
    std::unique_ptr<String<char, 256>[]> SnapshotFavorites(u32& outCount) const;
    static void SaveFavoritesSnapshot(const String<char, 256>* paths, u32 count);
    void RecordRecent(const char* fullPath);

    u32 GetFavoriteCount() const { return _favoriteCount; }
    const char* GetFavoritePath(u32 index) const { return _favorites[index].GetString(); }

    u32 GetRecentCount() const { return _recentCount; }
    const char* GetRecentPath(u32 index) const { return _recents[index].GetString(); }

private:
    std::array<String<char, 256>, MaxFavorites> _favorites;
    u32 _favoriteCount = 0;

    std::array<String<char, 256>, MaxRecents> _recents;
    u32 _recentCount = 0;

    bool _loaded = false;

    static void LoadPathList(const char* jsonPath, String<char, 256>* dst, u32 maxCount, u32& outCount);
    static void SavePathList(const char* jsonPath, const String<char, 256>* src, u32 count);
};
