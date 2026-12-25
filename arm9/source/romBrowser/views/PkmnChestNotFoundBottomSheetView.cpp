#include "common.h"
#include "gui/GraphicsContext.h"
#include "gui/input/InputProvider.h"
#include "themes/material/MaterialColorScheme.h"
#include "themes/IFontRepository.h"
#include "../IRomBrowserController.h"
#include "PkmnChestNotFoundBottomSheetView.h"

#define LABEL_X             20
#define TITLE_LABEL_Y       16
#define LINE1_LABEL_Y       44
#define PATH1_LABEL_Y       66
#define PATH2_LABEL_Y       84
#define HINT_LABEL_Y        136

PkmnChestNotFoundBottomSheetView::PkmnChestNotFoundBottomSheetView(
    IRomBrowserController* romBrowserController,
    const MaterialColorScheme* materialColorScheme,
    const IFontRepository* fontRepository)
    : _romBrowserController(romBrowserController)
    , _materialColorScheme(materialColorScheme)
    , _titleLabel(Label2DView::CreateShared(216, 16, 40, fontRepository->GetFont(FontType::Medium11)))
    , _line1Label(Label2DView::CreateShared(216, 16, 64, fontRepository->GetFont(FontType::Regular10)))
    , _path1Label(Label2DView::CreateShared(216, 16, 128, fontRepository->GetFont(FontType::Medium10)))
    , _path2Label(Label2DView::CreateShared(216, 16, 64, fontRepository->GetFont(FontType::Regular10)))
    , _hintLabel(Label2DView::CreateShared(216, 16, 48, fontRepository->GetFont(FontType::Medium7_5)))
{
    if (_romBrowserController->GetActiveMissingTool() == RomBrowserToolType::CoverDownloader)
    {
        _titleLabel->SetText(u"Cover Downloader Missing");
        _line1Label->SetText(u"Copy TwilightBoxart-DS-DSi.nds to:");
        const char* configuredPath = _romBrowserController->GetConfiguredCoverDownloaderPath();
        _path1Label->SetEllipsisStyle(LabelView::EllipsisStyle::Ellipsis);
        _path1Label->SetText(
            (configuredPath != nullptr && configuredPath[0] != '\0')
                ? configuredPath
                : "/_pico/tools/TwilightBoxart.nds");
        _path2Label->SetText(u"GitHub: KirovAir/TwilightBoxart");
        _hintLabel->SetText(u"Press A, B, or tap to close");
    }
    else
    {
        _titleLabel->SetText(u"PKMN-Chest Not Found");
        _line1Label->SetText(u"Copy latest git build pkmn-chest.nds:");
        const char* configuredPath = _romBrowserController->GetConfiguredPkmnChestPath();
        _path1Label->SetEllipsisStyle(LabelView::EllipsisStyle::Ellipsis);
        _path1Label->SetText(
            (configuredPath != nullptr && configuredPath[0] != '\0')
                ? configuredPath
                : "/_pico/tools/pkmn-chest.nds");
        _path2Label->SetText(u"or /_nds/pkmn-chest/pkmn-chest.nds");
        _hintLabel->SetText(u"Press A, B, or tap to close");
    }

    AddChildTail(_titleLabel.GetPointer());
    AddChildTail(_line1Label.GetPointer());
    AddChildTail(_path1Label.GetPointer());
    AddChildTail(_path2Label.GetPointer());
    AddChildTail(_hintLabel.GetPointer());
}

void PkmnChestNotFoundBottomSheetView::Update()
{
    BottomSheetView::Update();
    _titleLabel->SetPosition(LABEL_X, _position.y + TITLE_LABEL_Y);
    _line1Label->SetPosition(LABEL_X, _position.y + LINE1_LABEL_Y);
    _path1Label->SetPosition(LABEL_X, _position.y + PATH1_LABEL_Y);
    _path2Label->SetPosition(LABEL_X, _position.y + PATH2_LABEL_Y);
    _hintLabel->SetPosition(LABEL_X, _position.y + HINT_LABEL_Y);
}

void PkmnChestNotFoundBottomSheetView::Draw(GraphicsContext& graphicsContext)
{
    graphicsContext.SetClipArea(GetBounds());
    u32 oldPrio = graphicsContext.SetPriority(1);
    {
        auto backColor = _materialColorScheme->GetColor(md::sys::color::surfaceContainerLow);
        _titleLabel->SetBackgroundColor(backColor);
        _titleLabel->SetForegroundColor(_materialColorScheme->onSurface);
        _line1Label->SetBackgroundColor(backColor);
        _line1Label->SetForegroundColor(_materialColorScheme->onSurfaceVariant);
        _path1Label->SetBackgroundColor(backColor);
        _path1Label->SetForegroundColor(_materialColorScheme->primary);
        _path2Label->SetBackgroundColor(backColor);
        _path2Label->SetForegroundColor(_materialColorScheme->onSurfaceVariant);
        _hintLabel->SetBackgroundColor(backColor);
        _hintLabel->SetForegroundColor(_materialColorScheme->onSurfaceVariant);

        BottomSheetView::Draw(graphicsContext);
    }
    graphicsContext.SetPriority(oldPrio);
    graphicsContext.ResetClipArea();
}

bool PkmnChestNotFoundBottomSheetView::HandleInput(
    const InputProvider& inputProvider, FocusManager& focusManager)
{
    if (inputProvider.Triggered(InputKey::A) ||
        inputProvider.Triggered(InputKey::B) ||
        inputProvider.Triggered(InputKey::Y))
    {
        Close();
        return true;
    }
    return false;
}

void PkmnChestNotFoundBottomSheetView::HandlePenUp(const Point& lastTouchPoint, FocusManager& focusManager)
{
    if (GetBounds().Contains(lastTouchPoint))
    {
        Close();
        return;
    }
    BottomSheetView::HandlePenUp(lastTouchPoint, focusManager);
}

void PkmnChestNotFoundBottomSheetView::Close()
{
    _romBrowserController->HidePkmnChestNotFound();
}
