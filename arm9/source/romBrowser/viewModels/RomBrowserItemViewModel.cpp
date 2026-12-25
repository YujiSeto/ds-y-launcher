#include "common.h"
#include <strings.h>
#include "romBrowser/IRomBrowserController.h"
#include "RomBrowserViewModel.h"
#include "romBrowser/FileType/Nds/NdsFileType.h"
#include "sfx/UiSfx.h"
#include "RomBrowserItemViewModel.h"

void RomBrowserItemViewModel::Activate()
{
    if (_index >= 0)
    {
        const auto& item = _romBrowserController->GetRomBrowserViewModel()->GetFileInfoManager().GetItem(_index);
        if (item.GetFileType()->GetClassification() == FileTypeClassification::Folder)
        {
            UiSfx::Play(UiSfx::Sound::Confirm);
            _romBrowserController->NavigateToPath(item.GetFileName());
        }
        else
        {
            _romBrowserController->LaunchFile(item);
        }
    }
}

void RomBrowserItemViewModel::ShowGameInfo()
{
    if (_index >= 0)
    {
        const auto& item = _romBrowserController->GetRomBrowserViewModel()->GetFileInfoManager().GetItem(_index);
        const auto* fileType = item.GetFileType();
        if (fileType == &NdsFileType::sInstance ||
            (fileType->GetShortName() != nullptr && !strcasecmp(fileType->GetShortName(), "gba")))
        {
            _romBrowserController->ShowGameInfo(item);
        }
    }
}
