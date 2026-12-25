#include "common.h"
#include "gui/GraphicsContext.h"
#include "gui/VramContext.h"
#include "gui/IVramManager.h"
#include "hGridIcon.h"
#include "vGridIcon.h"
#include "bannerListIcon.h"
#include "listIcon.h"
#include "sortNameAscendingIcon.h"
#include "sortNameDescendingIcon.h"
#include "recentIcon.h"
#include "gamesIcon.h"
#include "picturesIcon.h"
#include "musicIcon.h"
#include "moviesIcon.h"
#include "unknownIcon.h"
#include "coverflowIcon.h"
#include "themeIcon.h"
#include "splashIcon.h"
#include "sfxIcon.h"
#include "statusBarIcon.h"
#include "../IRomBrowserController.h"
#include "gui/input/InputProvider.h"
#include "themes/material/MaterialColorScheme.h"
#include "themes/IFontRepository.h"
#include "core/mini-printf.h"
#include "sharedMemory.h"
#include "sfx/UiSfx.h"
#include "DisplaySettingsBottomSheetView.h"

#define TITLE_LABEL_X       20
#define TITLE_LABEL_Y       16

#define THEME_BUTTON_X      212
#define THEME_BUTTON_Y      (TITLE_LABEL_Y - 7)

#define LAYOUT_LABEL_X      20
#define LAYOUT_LABEL_Y      46

#define SORTING_LABEL_X     20
#define SORTING_LABEL_Y     78

#define SYSTEM_LABEL_X      20
#define SYSTEM_LABEL_Y      110

#define HINT_LABEL_X        20
#define HINT_LABEL_Y        140

static RomBrowserLayout sRomBrowserDisplayModes[4] =
{
    [0] = RomBrowserLayout::HorizontalIconGrid,
    [1] = RomBrowserLayout::VerticalIconGrid,
    [2] = RomBrowserLayout::BannerList,
    [3] = RomBrowserLayout::CoverFlow
};

static RomBrowserSortMode sRomBrowserSortModes[4] =
{
    [0] = RomBrowserSortMode::NameAscending,
    [1] = RomBrowserSortMode::NameDescending,
    [2] = RomBrowserSortMode::LastModified
};

DisplaySettingsBottomSheetView::DisplaySettingsBottomSheetView(
    DisplaySettingsViewModel* viewModel, const MaterialColorScheme* materialColorScheme,
    const IFontRepository* fontRepository, FocusManager* focusManager)
    : _viewModel(viewModel)
    , _titleLabel(Label2DView::CreateShared(128, 16, 25, fontRepository->GetFont(FontType::Medium11)))
    , _themeButton(IconButton2DView::CreateShared(
        IconButtonView::Type::Standard,
        IconButtonView::State::NoToggle,
        md::sys::color::surfaceContainerLow,
        materialColorScheme))
    , _layoutLabel(Label2DView::CreateShared(64, 16, 25, fontRepository->GetFont(FontType::Regular10)))
    , _sortingLabel(Label2DView::CreateShared(64, 16, 25, fontRepository->GetFont(FontType::Regular10)))
    , _systemLabel(Label2DView::CreateShared(64, 16, 25, fontRepository->GetFont(FontType::Regular10)))
    , _hintLabel(Label2DView::CreateShared(216, 16, 64, fontRepository->GetFont(FontType::Medium7_5)))
    , _materialColorScheme(materialColorScheme)
    , _focusManager(focusManager)
{
    _titleLabel->SetText(u"Settings");
    AddChildTail(_titleLabel.GetPointer());

    _themeButton->SetAction([] (IconButtonView*, void* arg)
    {
        ((DisplaySettingsBottomSheetView*)arg)->_viewModel->GotoSettingsScreen();
    }, this);
    AddChildTail(_themeButton.GetPointer());

    _layoutLabel->SetText(u"Layout");
    AddChildTail(_layoutLabel.GetPointer());
    _sortingLabel->SetText(u"Sorting");
    AddChildTail(_sortingLabel.GetPointer());
    _systemLabel->SetText(u"System");
    AddChildTail(_systemLabel.GetPointer());
    _hintLabel->SetText(u"");
    AddChildTail(_hintLabel.GetPointer());

    for (auto& layoutOption : _layoutOptions)
    {
        layoutOption = CreateLayoutOptionIconButton();
        AddChildTail(layoutOption.GetPointer());
    }

    for (auto& sortOption : _sortOptions)
    {
        sortOption = CreateSortOptionIconButton();
        AddChildTail(sortOption.GetPointer());
    }

    for (auto& systemOption : _systemOptions)
    {
        systemOption = CreateSystemOptionIconButton();
        AddChildTail(systemOption.GetPointer());
    }
}

SharedPtr<IconButton2DView> DisplaySettingsBottomSheetView::CreateLayoutOptionIconButton()
{
    auto layoutOption = IconButton2DView::CreateShared(
        IconButtonView::Type::Tonal,
        IconButtonView::State::ToggleUnselected,
        md::sys::color::surfaceContainerLow,
        _materialColorScheme
    );
    layoutOption->SetAction([] (IconButtonView* sender, void* arg)
    {
        auto self = reinterpret_cast<DisplaySettingsBottomSheetView*>(arg);
        for (u32 i = 0; i < self->_layoutOptions.size(); i++)
        {
            if (self->_layoutOptions[i].GetPointer() == sender)
            {
                self->_viewModel->SetRomBrowserDisplayMode(sRomBrowserDisplayModes[i]);
                break;
            }
        }
    }, this);
    return layoutOption;
}

SharedPtr<IconButton2DView> DisplaySettingsBottomSheetView::CreateSortOptionIconButton()
{
    auto sortOption = IconButton2DView::CreateShared(
        IconButtonView::Type::Tonal,
        IconButtonView::State::ToggleUnselected,
        md::sys::color::surfaceContainerLow,
        _materialColorScheme
    );
    sortOption->SetAction([] (IconButtonView* sender, void* arg)
    {
        auto self = reinterpret_cast<DisplaySettingsBottomSheetView*>(arg);
        for (u32 i = 0; i < self->_sortOptions.size(); i++)
        {
            if (self->_sortOptions[i].GetPointer() == sender)
            {
                self->_viewModel->SetRomBrowserSortMode(sRomBrowserSortModes[i]);
                break;
            }
        }
    }, this);
    return sortOption;
}

SharedPtr<IconButton2DView> DisplaySettingsBottomSheetView::CreateSystemOptionIconButton()
{
    auto systemOption = IconButton2DView::CreateShared(
        IconButtonView::Type::Tonal,
        IconButtonView::State::ToggleUnselected,
        md::sys::color::surfaceContainerLow,
        _materialColorScheme
    );
    systemOption->SetAction([] (IconButtonView* sender, void* arg)
    {
        auto self = reinterpret_cast<DisplaySettingsBottomSheetView*>(arg);
        if (self->_systemOptions[0].GetPointer() == sender)
            self->_viewModel->ToggleShowSplash();
        else if (self->_systemOptions[1].GetPointer() == sender)
            self->_viewModel->ToggleUiSfxEnabled();
        else if (self->_systemOptions[2].GetPointer() == sender)
            self->_viewModel->ToggleShowStatusBar();
    }, this);
    return systemOption;
}

void DisplaySettingsBottomSheetView::InitVram(const VramContext& vramContext)
{
    BottomSheetView::InitVram(vramContext);

    const auto objVramManager = vramContext.GetObjVramManager();
    if (objVramManager)
    {
        _themeButton->SetIconVramOffset(LoadIcon(*objVramManager, themeIconTiles, themeIconTilesLen));

        // layout options
        _layoutOptions[0]->SetIconVramOffset(LoadIcon(*objVramManager, hGridIconTiles, hGridIconTilesLen));
        _layoutOptions[1]->SetIconVramOffset(LoadIcon(*objVramManager, vGridIconTiles, vGridIconTilesLen));
        _layoutOptions[2]->SetIconVramOffset(LoadIcon(*objVramManager, bannerListIconTiles, bannerListIconTilesLen));
        _layoutOptions[3]->SetIconVramOffset(LoadIcon(*objVramManager, coverflowIconTiles, coverflowIconTilesLen));

        // sort options
        _sortOptions[0]->SetIconVramOffset(LoadIcon(*objVramManager, sortNameAscendingIconTiles, sortNameAscendingIconTilesLen));
        _sortOptions[1]->SetIconVramOffset(LoadIcon(*objVramManager, sortNameDescendingIconTiles, sortNameDescendingIconTilesLen));

        // system options
        _systemOptions[0]->SetIconVramOffset(LoadIcon(*objVramManager, splashIconTiles, splashIconTilesLen));
        _systemOptions[1]->SetIconVramOffset(LoadIcon(*objVramManager, sfxIconTiles, sfxIconTilesLen));
        _systemOptions[2]->SetIconVramOffset(LoadIcon(*objVramManager, statusBarIconTiles, statusBarIconTilesLen));
    }
}

void DisplaySettingsBottomSheetView::UpdateLabels()
{
    _titleLabel->SetPosition(TITLE_LABEL_X, _position.y + TITLE_LABEL_Y);
    _layoutLabel->SetPosition(LAYOUT_LABEL_X, _position.y + LAYOUT_LABEL_Y);
    _sortingLabel->SetPosition(SORTING_LABEL_X, _position.y + SORTING_LABEL_Y);
    _systemLabel->SetPosition(SYSTEM_LABEL_X, _position.y + SYSTEM_LABEL_Y);
    _hintLabel->SetPosition(HINT_LABEL_X, _position.y + HINT_LABEL_Y);
}

void DisplaySettingsBottomSheetView::UpdateHintLabel()
{
    const View* focus = _focusManager->GetCurrentFocus().GetPointer();
    bool showSplash = _viewModel->GetShowSplash();
    bool uiSfx = _viewModel->GetUiSfxEnabled();
    bool showStatusBar = _viewModel->GetShowStatusBar();
    if (focus == _lastFocusedView &&
        showSplash == _lastShowSplash &&
        uiSfx == _lastUiSfx &&
        showStatusBar == _lastStatusBar)
    {
        return;
    }
    _lastFocusedView = focus;
    _lastShowSplash = showSplash;
    _lastUiSfx = uiSfx;
    _lastStatusBar = showStatusBar;

    if (focus == _themeButton.GetPointer())
        _hintLabel->SetText(u"Themes (Light / Dark / Custom)");
    else if (focus == _layoutOptions[0].GetPointer())
        _hintLabel->SetText(u"Layout: Horizontal Icon Grid");
    else if (focus == _layoutOptions[1].GetPointer())
        _hintLabel->SetText(u"Layout: Vertical Icon Grid");
    else if (focus == _layoutOptions[2].GetPointer())
        _hintLabel->SetText(u"Layout: Banner List");
    else if (focus == _layoutOptions[3].GetPointer())
        _hintLabel->SetText(u"Layout: Cover Flow");
    else if (focus == _sortOptions[0].GetPointer())
        _hintLabel->SetText(u"Sort: Name (A - Z)");
    else if (focus == _sortOptions[1].GetPointer())
        _hintLabel->SetText(u"Sort: Name (Z - A)");
    else if (focus == _systemOptions[0].GetPointer())
        _hintLabel->SetText(showSplash ? u"Boot Splash Screen: ON" : u"Boot Splash Screen: OFF");
    else if (focus == _systemOptions[1].GetPointer())
        _hintLabel->SetText(uiSfx ? u"UI Sound Effects: ON" : u"UI Sound Effects: OFF");
    else if (focus == _systemOptions[2].GetPointer())
        _hintLabel->SetText(showStatusBar ? u"DSi Top Status Bar: ON" : u"DSi Top Status Bar: OFF");
    else
        _hintLabel->SetText(u"");
}

void DisplaySettingsBottomSheetView::Update()
{
    BottomSheetView::Update();
    _themeButton->SetPosition(THEME_BUTTON_X, _position.y + THEME_BUTTON_Y);
    UpdateLabels();
    auto selectedDisplayMode = _viewModel->GetRomBrowserDisplayMode();
    int x = 70;
    u32 idx = 0;
    for (auto& layoutOption : _layoutOptions)
    {
        layoutOption->SetPosition(x, _position.y + 38);
        layoutOption->SetState(sRomBrowserDisplayModes[idx] == selectedDisplayMode
            ? IconButtonView::State::ToggleSelected
            : IconButtonView::State::ToggleUnselected);
        x += 32;
        idx++;
    }
    auto selectedSortMode = _viewModel->GetRomBrowserSortMode();
    x = 70;
    idx = 0;
    for (auto& sortOption : _sortOptions)
    {
        sortOption->SetPosition(x, _position.y + 70);
        sortOption->SetState(sRomBrowserSortModes[idx] == selectedSortMode
            ? IconButtonView::State::ToggleSelected
            : IconButtonView::State::ToggleUnselected);
        x += 32;
        idx++;
    }
    const bool systemStates[3] =
    {
        _viewModel->GetShowSplash(),
        _viewModel->GetUiSfxEnabled(),
        _viewModel->GetShowStatusBar()
    };
    x = 70;
    for (u32 i = 0; i < _systemOptions.size(); i++)
    {
        _systemOptions[i]->SetPosition(x, _position.y + 102);
        _systemOptions[i]->SetState(systemStates[i]
            ? IconButtonView::State::ToggleSelected
            : IconButtonView::State::ToggleUnselected);
        x += 32;
    }
    UpdateHintLabel();
}

void DisplaySettingsBottomSheetView::Draw(GraphicsContext& graphicsContext)
{
    graphicsContext.SetClipArea(GetBounds());
    u32 oldPrio = graphicsContext.SetPriority(1);
    {
        auto backColor = _materialColorScheme->GetColor(md::sys::color::surfaceContainerLow);
        _titleLabel->SetBackgroundColor(backColor);
        _titleLabel->SetForegroundColor(_materialColorScheme->onSurface);
        _layoutLabel->SetBackgroundColor(backColor);
        _layoutLabel->SetForegroundColor(_materialColorScheme->onSurfaceVariant);
        _sortingLabel->SetBackgroundColor(backColor);
        _sortingLabel->SetForegroundColor(_materialColorScheme->onSurfaceVariant);
        _systemLabel->SetBackgroundColor(backColor);
        _systemLabel->SetForegroundColor(_materialColorScheme->onSurfaceVariant);
        _hintLabel->SetBackgroundColor(backColor);
        _hintLabel->SetForegroundColor(_materialColorScheme->onSurfaceVariant);
        BottomSheetView::Draw(graphicsContext);
    }
    graphicsContext.SetPriority(oldPrio);
    graphicsContext.ResetClipArea();
}

bool DisplaySettingsBottomSheetView::HandleInput(
    const InputProvider& inputProvider, FocusManager& focusManager)
{
    if (inputProvider.Triggered(InputKey::B))
    {
        _viewModel->Close();
        return true;
    }
    else if (inputProvider.Triggered(InputKey::L) || inputProvider.Triggered(InputKey::R))
    {
        u16 status = SHARED_BACKLIGHT_STATUS;
        if (status & SHARED_BACKLIGHT_VALID)
        {
            int level = status & SHARED_BACKLIGHT_LEVEL_MASK;
            int maxLevel = (status & SHARED_BACKLIGHT_MAX_MASK) >> SHARED_BACKLIGHT_MAX_SHIFT;
            if (inputProvider.Triggered(InputKey::L) && level > 0)
                level--;
            else if (inputProvider.Triggered(InputKey::R) && level < maxLevel)
                level++;
            SHARED_BACKLIGHT_REQ = SHARED_BACKLIGHT_REQ_FLAG | (u16)level;
            UiSfx::Play(UiSfx::Sound::Move);
            char buf[48];
            mini_snprintf(buf, sizeof(buf), "Screen Brightness: %d / %d  (L / R)", level + 1, maxLevel + 1);
            _hintLabel->SetText(buf);
        }
        return true;
    }
    return false;
}

SharedPtr<View> DisplaySettingsBottomSheetView::MoveFocus(const SharedPtr<View>& currentFocus,
    FocusMoveDirection direction, View* source)
{
    if (currentFocus.GetPointer() == _themeButton.GetPointer())
    {
        if (direction == FocusMoveDirection::Down)
        {
            return _layoutOptions[0];
        }
        else
        {
            return nullptr;
        }
    }

    int idx = 0;
    for (auto& layoutOption : _layoutOptions)
    {
        if (currentFocus.GetPointer() == layoutOption.GetPointer())
        {
            if (direction == FocusMoveDirection::Left)
            {
                if (--idx < 0)
                    idx += _layoutOptions.size();
                return _layoutOptions[idx];
            }
            else if (direction == FocusMoveDirection::Right)
            {
                if (++idx >= (int)_layoutOptions.size())
                    idx = 0;
                return _layoutOptions[idx];
            }
            else if (direction == FocusMoveDirection::Up)
            {
                return _themeButton;
            }
            else //if (direction == FocusMoveDirection::Down)
            {
                if (idx >= (int)_sortOptions.size())
                    idx = _sortOptions.size() - 1;
                return _sortOptions[idx];
            }
        }
        idx++;
    }
    idx = 0;
    for (auto& sortOption : _sortOptions)
    {
        if (currentFocus.GetPointer() == sortOption.GetPointer())
        {
            if (direction == FocusMoveDirection::Left)
            {
                if (--idx < 0)
                    idx += _sortOptions.size();
                return _sortOptions[idx];
            }
            else if (direction == FocusMoveDirection::Right)
            {
                if (++idx >= (int)_sortOptions.size())
                    idx = 0;
                return _sortOptions[idx];
            }
            else if (direction == FocusMoveDirection::Up)
            {
                if (idx >= (int)_layoutOptions.size())
                    idx = _layoutOptions.size() - 1;
                return _layoutOptions[idx];
            }
            else if (direction == FocusMoveDirection::Down)
            {
                if (idx >= (int)_systemOptions.size())
                    idx = _systemOptions.size() - 1;
                return _systemOptions[idx];
            }
        }
        idx++;
    }
    idx = 0;
    for (auto& systemOption : _systemOptions)
    {
        if (currentFocus.GetPointer() == systemOption.GetPointer())
        {
            if (direction == FocusMoveDirection::Left)
            {
                if (--idx < 0)
                    idx += _systemOptions.size();
                return _systemOptions[idx];
            }
            else if (direction == FocusMoveDirection::Right)
            {
                if (++idx >= (int)_systemOptions.size())
                    idx = 0;
                return _systemOptions[idx];
            }
            else if (direction == FocusMoveDirection::Up)
            {
                if (idx >= (int)_sortOptions.size())
                    idx = _sortOptions.size() - 1;
                return _sortOptions[idx];
            }
        }
        idx++;
    }
    return nullptr;
}

void DisplaySettingsBottomSheetView::SetGraphics(
    const IconButton2DView::VramToken& iconButtonVramToken)
{
    _themeButton->SetGraphics(iconButtonVramToken);
    for (auto& layoutOption : _layoutOptions)
    {
        layoutOption->SetGraphics(iconButtonVramToken);
    }
    for (auto& sortOption : _sortOptions)
    {
        sortOption->SetGraphics(iconButtonVramToken);
    }
    for (auto& systemOption : _systemOptions)
    {
        systemOption->SetGraphics(iconButtonVramToken);
    }
}

void DisplaySettingsBottomSheetView::Close()
{
    _viewModel->Close();
}

u32 DisplaySettingsBottomSheetView::LoadIcon(IVramManager& vramManager,
    const unsigned int* tiles, u32 tilesLength) const
{
    u32 vramOffset = vramManager.Alloc(tilesLength);
    dma_ntrCopy32(3, tiles, vramManager.GetVramAddress(vramOffset), tilesLength);
    return vramOffset;
}