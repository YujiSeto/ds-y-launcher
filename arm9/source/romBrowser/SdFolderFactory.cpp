#include "common.h"
#include <string.h>
#include <strings.h>
#include <vector>
#include "core/StringUtil.h"
#include "fat/Directory.h"
#include "FileInfo.h"
#include "FileType/Folder/FolderFileType.h"
#include "SdFolderFactory.h"

std::unique_ptr<SdFolder> SdFolderFactory::CreateFromPath(const char* path) const
{
    Directory directory;
    if (directory.Open(path) != FR_OK)
        return nullptr;

    int count = 0;
    int bufferSize = 8;
    auto fileInfos = (FileInfo**)malloc(sizeof(FileInfo*) * bufferSize);
    auto sdFileInfo = std::make_unique<FILINFO>();
    while (true)
    {
        if (directory.Read(sdFileInfo.get()) != FR_OK)
            return nullptr;

        if (sdFileInfo->fname[0] == 0)
            break;

        if (count >= bufferSize)
        {
            bufferSize *= 2;
            fileInfos = (FileInfo**)realloc(fileInfos, sizeof(FileInfo*) * bufferSize);
        }
        auto fileType = sdFileInfo->fattrib & AM_DIR
            ? &FolderFileType::sInstance
            : _fileTypeProvider->GetFileType(sdFileInfo->fname);
        fileInfos[count++] = new FileInfo(sdFileInfo->fname, fileType,
            FastFileRef(directory.GetFatFsDirectory(), sdFileInfo.get()), sdFileInfo->fattrib);
    }

    return std::make_unique<SdFolder>(fileInfos, count);
}

std::unique_ptr<SdFolder> SdFolderFactory::CreateFromFilePaths(const char* const* paths, u32 pathCount) const
{
    int count = 0;
    int bufferSize = pathCount > 0 ? (int)pathCount : 1;
    auto fileInfos = (FileInfo**)malloc(sizeof(FileInfo*) * bufferSize);
    auto sdFileInfo = std::make_unique<FILINFO>();

    for (u32 i = 0; i < pathCount; i++)
    {
        const char* fullPath = paths[i];
        if (!fullPath || fullPath[0] == '\0')
            continue;

        const char* lastSlash = strrchr(fullPath, '/');
        char dirPath[256];
        const char* targetName = fullPath;
        if (lastSlash)
        {
            u32 dirLen = (u32)(lastSlash - fullPath);
            if (dirLen == 0)
            {
                dirPath[0] = '/';
                dirPath[1] = '\0';
            }
            else
            {
                if (dirLen >= sizeof(dirPath))
                    dirLen = sizeof(dirPath) - 1;
                memcpy(dirPath, fullPath, dirLen);
                dirPath[dirLen] = '\0';
            }
            targetName = lastSlash + 1;
        }
        else
        {
            dirPath[0] = '/';
            dirPath[1] = '\0';
        }

        if (targetName[0] == '\0')
            continue;

        Directory directory;
        if (directory.Open(dirPath) != FR_OK)
            continue;

        while (directory.Read(sdFileInfo.get()) == FR_OK && sdFileInfo->fname[0] != 0)
        {
            if (!(sdFileInfo->fattrib & AM_DIR) && !strcasecmp(sdFileInfo->fname, targetName))
            {
                auto fileType = _fileTypeProvider->GetFileType(sdFileInfo->fname);
                if (fileType->GetClassification() != FileTypeClassification::Unknown)
                {
                    if (count >= bufferSize)
                    {
                        bufferSize *= 2;
                        fileInfos = (FileInfo**)realloc(fileInfos, sizeof(FileInfo*) * bufferSize);
                    }
                    fileInfos[count++] = new FileInfo(sdFileInfo->fname, fileType,
                        FastFileRef(directory.GetFatFsDirectory(), sdFileInfo.get()),
                        sdFileInfo->fattrib, fullPath);
                }
                break;
            }
        }
    }

    return std::make_unique<SdFolder>(fileInfos, count);
}