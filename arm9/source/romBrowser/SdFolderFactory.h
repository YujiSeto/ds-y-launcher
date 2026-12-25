#pragma once
#include <memory>
#include "SdFolder.h"
#include "FileType/IFileTypeProvider.h"

class SdFolderFactory
{
public:
    SdFolderFactory(const IFileTypeProvider* fileTypeProvider)
        : _fileTypeProvider(fileTypeProvider) { }

    std::unique_ptr<SdFolder> CreateFromPath(const char* path) const;
    std::unique_ptr<SdFolder> CreateFromFilePaths(const char* const* paths, u32 pathCount) const;

private:
    const IFileTypeProvider* _fileTypeProvider;
};