#include "common.h"
#include <algorithm>
#include <string.h>
#include <libtwl/dma/dmaNitro.h>
#include "gui/GraphicsContext.h"
#include "gui/VramContext.h"
#include "gui/IVramManager.h"
#include "gui/OamBuilder.h"
#include "gui/OamManager.h"
#include "gui/palette/GradientPalette.h"
#include "gui/input/InputProvider.h"
#include "core/math/RgbMixer.h"
#include "core/mini-printf.h"
#include "themes/material/MaterialColorScheme.h"
#include "themes/IFontRepository.h"
#include "cheatSelector.h"
#include "picoLoader7.h"
#include "sfx/UiSfx.h"
#include "DisplaySettingsBottomSheetView.h"

#define TITLE_LABEL_X       18
#define TITLE_LABEL_Y       10

#define PAGE_LABEL_X        168
#define PAGE_LABEL_Y        12

#define LIST_X              16
#define LIST_Y              30
#define LIST_WIDTH          224
#define ROW_HEIGHT          22
#define NAME_LABEL_X        24
#define VALUE_LABEL_X       122

#define HINT_LABEL_X        18
#define HINT_LABEL_Y        145

static constexpr RomBrowserLayout sLayouts[4] =
{
    RomBrowserLayout::HorizontalIconGrid,
    RomBrowserLayout::VerticalIconGrid,
    RomBrowserLayout::BannerList,
    RomBrowserLayout::CoverFlow
};

static constexpr const char* sLayoutNames[4] =
{
    "Horiz. Grid",
    "Vert. Grid",
    "Banner List",
    "Cover Flow"
};

struct ExitComboPreset
{
    u16 mask;
    const char* label;
};

static constexpr ExitComboPreset sExitCombos[6] =
{
    { 0x0314, "L+R+Right+SEL" },
    { 0x0384, "L+R+Down+SEL" },
    { 0x0344, "L+R+Up+SEL" },
    { 0x0324, "L+R+Left+SEL" },
    { 0x0388, "L+R+Down+STA" },
    { 0x0318, "L+R+Right+STA" }
};

struct GameLangPreset
{
    u8 code;
    const char* label;
};

static constexpr GameLangPreset sGameLanguages[7] =
{
    { PLOAD_GAME_LANGUAGE_AUTO,     "Auto" },
    { PLOAD_GAME_LANGUAGE_ENGLISH,  "English" },
    { PLOAD_GAME_LANGUAGE_SPANISH,  "Spanish" },
    { PLOAD_GAME_LANGUAGE_FRENCH,   "French" },
    { PLOAD_GAME_LANGUAGE_GERMAN,   "German" },
    { PLOAD_GAME_LANGUAGE_ITALIAN,  "Italian" },
    { PLOAD_GAME_LANGUAGE_JAPANESE, "Japanese" }
};

static constexpr const char16_t* sItemNames[DisplaySettingsBottomSheetView::ITEM_COUNT] =
{
    u"Appearance",
    u"Layout",
    u"Sorting",
    u"Status Bar",
    u"Boot Splash",
    u"UI Sound",
    u"Games Folder",
    u"In-Game Exit",
    u"Game Lang"
};

static int findExitComboIndex(u16 mask)
{
    for (int i = 0; i < 6; i++)
    {
        if (sExitCombos[i].mask == mask)
            return i;
    }
    return 0;
}

static int findGameLanguageIndex(u8 code)
{
    for (int i = 0; i < 7; i++)
    {
        if (sGameLanguages[i].code == code)
            return i;
    }
    return 0;
}

static const char* stripDrive(const char* raw)
{
    if (!raw || !raw[0])
        return "/";
    const char* colon = strchr(raw, ':');
    return (colon && colon[1]) ? (colon + 1) : raw;
}

DisplaySettingsBottomSheetView::DisplaySettingsBottomSheetView(
    DisplaySettingsViewModel* viewModel, const MaterialColorScheme* materialColorScheme,
    const IFontRepository* fontRepository, FocusManager* focusManager)
    : _viewModel(viewModel)
    , _materialColorScheme(materialColorScheme)
    , _focusManager(focusManager)
    , _titleLabel(Label2DView::CreateShared(140, 16, 24, fontRepository->GetFont(FontType::Medium11)))
    , _pageLabel(Label2DView::CreateShared(70, 16, 16, fontRepository->GetFont(FontType::Medium7_5)))
    , _hintLabel(Label2DView::CreateShared(220, 16, 64, fontRepository->GetFont(FontType::Medium7_5)))
{
    _titleLabel->SetText(u"Settings");
    _pageLabel->SetHorizontalAlignment(Alignment::End);
    _hintLabel->SetEllipsisStyle(LabelView::EllipsisStyle::Ellipsis);

    AddChildTail(_titleLabel.GetPointer());
    AddChildTail(_pageLabel.GetPointer());
    AddChildTail(_hintLabel.GetPointer());

    for (int i = 0; i < VISIBLE_ROWS; i++)
    {
        _nameLabels[i] = Label2DView::CreateShared(96, 16, 24, fontRepository->GetFont(FontType::Regular10));
        _nameLabels[i]->SetEllipsisStyle(LabelView::EllipsisStyle::Ellipsis);
        _valueLabels[i] = Label2DView::CreateShared(112, 16, 28, fontRepository->GetFont(FontType::Medium10));
        _valueLabels[i]->SetHorizontalAlignment(Alignment::End);
        _valueLabels[i]->SetEllipsisStyle(LabelView::EllipsisStyle::Ellipsis);
        AddChildTail(_nameLabels[i].GetPointer());
        AddChildTail(_valueLabels[i].GetPointer());
    }

    RefreshVisibleRows();
}

void DisplaySettingsBottomSheetView::InitVram(const VramContext& vramContext)
{
    BottomSheetView::InitVram(vramContext);

    const auto objVramManager = vramContext.GetObjVramManager();
    if (objVramManager)
    {
        _selectorVramOffset = objVramManager->Alloc(cheatSelectorTilesLen);
        dma_ntrCopy32(3, cheatSelectorTiles,
            objVramManager->GetVramAddress(_selectorVramOffset), cheatSelectorTilesLen);
    }
}

void DisplaySettingsBottomSheetView::RefreshVisibleRows()
{
    if (_scrollOffset == 0)
        _pageLabel->SetText(u"1 / 2  v");
    else if (_scrollOffset >= ITEM_COUNT - VISIBLE_ROWS)
        _pageLabel->SetText(u"^  2 / 2");
    else
        _pageLabel->SetText(u"^  1-2  v");

    for (int i = 0; i < VISIBLE_ROWS; i++)
    {
        RefreshRow(i, _scrollOffset + i);
    }
    UpdateHintForSelectedItem();
    _dirty = false;
}

void DisplaySettingsBottomSheetView::RefreshRow(int visibleIdx, int itemIdx)
{
    _nameLabels[visibleIdx]->SetText(sItemNames[itemIdx]);

    bool sel = (itemIdx == _selectedIndex);
    char buf[40];
    switch (itemIdx)
    {
        case ItemAppearance:
        {
            const char* mode = _viewModel->IsDarkAppearance() ? "Dark" : "Light";
            if (sel)
                mini_snprintf(buf, sizeof(buf), "< %s >", mode);
            else
                mini_snprintf(buf, sizeof(buf), "%s", mode);
            _valueLabels[visibleIdx]->SetText(buf);
            break;
        }
        case ItemLayout:
        {
            auto mode = _viewModel->GetRomBrowserDisplayMode();
            int idx = 0;
            for (int i = 0; i < 4; i++)
            {
                if (sLayouts[i] == mode)
                {
                    idx = i;
                    break;
                }
            }
            if (sel)
                mini_snprintf(buf, sizeof(buf), "< %s >", sLayoutNames[idx]);
            else
                mini_snprintf(buf, sizeof(buf), "%s", sLayoutNames[idx]);
            _valueLabels[visibleIdx]->SetText(buf);
            break;
        }
        case ItemSorting:
        {
            const char* label = (_viewModel->GetRomBrowserSortMode() == RomBrowserSortMode::NameDescending)
                ? "Z - A" : "A - Z";
            if (sel)
                mini_snprintf(buf, sizeof(buf), "< %s >", label);
            else
                mini_snprintf(buf, sizeof(buf), "%s", label);
            _valueLabels[visibleIdx]->SetText(buf);
            break;
        }
        case ItemStatusBar:
            _valueLabels[visibleIdx]->SetText(_viewModel->GetShowStatusBar() ? u"ON" : u"OFF");
            break;
        case ItemBootSplash:
            _valueLabels[visibleIdx]->SetText(_viewModel->GetShowSplash() ? u"ON" : u"OFF");
            break;
        case ItemUiSfx:
            _valueLabels[visibleIdx]->SetText(_viewModel->GetUiSfxEnabled() ? u"ON" : u"OFF");
            break;
        case ItemStartupFolder:
        {
            const char* defFolder = _viewModel->GetDefaultFolder();
            _valueLabels[visibleIdx]->SetText(
                (defFolder != nullptr && defFolder[0] != '\0') ? defFolder : "Auto");
            break;
        }
        case ItemInGameExit:
        {
            const char* label = sExitCombos[findExitComboIndex(_viewModel->GetExitComboKeys())].label;
            if (sel)
                mini_snprintf(buf, sizeof(buf), "< %s >", label);
            else
                mini_snprintf(buf, sizeof(buf), "%s", label);
            _valueLabels[visibleIdx]->SetText(buf);
            break;
        }
        case ItemGameLanguage:
        {
            const char* label = sGameLanguages[findGameLanguageIndex(_viewModel->GetGameLanguage())].label;
            if (sel)
                mini_snprintf(buf, sizeof(buf), "< %s >", label);
            else
                mini_snprintf(buf, sizeof(buf), "%s", label);
            _valueLabels[visibleIdx]->SetText(buf);
            break;
        }
        default:
            _valueLabels[visibleIdx]->SetText(u"");
            break;
    }
}

void DisplaySettingsBottomSheetView::UpdateHintForSelectedItem()
{
    switch (_selectedIndex)
    {
        case ItemAppearance:
            _hintLabel->SetText(u"Switch minimalist DS Dark / DS Light mode");
            break;
        case ItemLayout:
            _hintLabel->SetText(u"Change how games are displayed");
            break;
        case ItemSorting:
            _hintLabel->SetText(u"Sort games alphabetically");
            break;
        case ItemStatusBar:
            _hintLabel->SetText(u"Show profile name, clock & battery on top");
            break;
        case ItemBootSplash:
            _hintLabel->SetText(u"Show minimalist Nintendo DS splash on boot");
            break;
        case ItemUiSfx:
            _hintLabel->SetText(u"Play subtle menu sound effects");
            break;
        case ItemStartupFolder:
        {
            char buf[64];
            mini_snprintf(buf, sizeof(buf), "A: Pin '%s'  |  X: Auto", stripDrive(_viewModel->GetCurrentFolderPath()));
            _hintLabel->SetText(buf);
            break;
        }
        case ItemInGameExit:
            _hintLabel->SetText(u"Hold combo in DS games (Pico Loader Enhanced)");
            break;
        case ItemGameLanguage:
            _hintLabel->SetText(u"Force DS game language (Pico Loader Enhanced)");
            break;
        default:
            _hintLabel->SetText(u"D-Pad: Move   A: Change   B: Close");
            break;
    }
}

bool DisplaySettingsBottomSheetView::IsItemValueAccent(int itemIdx) const
{
    if (itemIdx == _selectedIndex)
        return true;

    switch (itemIdx)
    {
        case ItemStatusBar:
            return _viewModel->GetShowStatusBar();
        case ItemBootSplash:
            return _viewModel->GetShowSplash();
        case ItemUiSfx:
            return _viewModel->GetUiSfxEnabled();
        case ItemStartupFolder:
        {
            const char* def = _viewModel->GetDefaultFolder();
            return def != nullptr && def[0] != '\0';
        }
        default:
            return false;
    }
}

void DisplaySettingsBottomSheetView::EnsureSelectionVisible()
{
    if (_selectedIndex < _scrollOffset)
        _scrollOffset = _selectedIndex;
    else if (_selectedIndex >= _scrollOffset + VISIBLE_ROWS)
        _scrollOffset = _selectedIndex - VISIBLE_ROWS + 1;
}

void DisplaySettingsBottomSheetView::AdjustItem(int itemIdx, int delta)
{
    switch (itemIdx)
    {
        case ItemAppearance:
            _viewModel->ToggleAppearance();
            break;
        case ItemLayout:
        {
            auto mode = _viewModel->GetRomBrowserDisplayMode();
            int idx = 0;
            for (int i = 0; i < 4; i++)
            {
                if (sLayouts[i] == mode)
                {
                    idx = i;
                    break;
                }
            }
            idx = (idx + delta + 4) % 4;
            _viewModel->SetRomBrowserDisplayMode(sLayouts[idx]);
            _dirty = true;
            break;
        }
        case ItemSorting:
        {
            auto sort = _viewModel->GetRomBrowserSortMode();
            _viewModel->SetRomBrowserSortMode(
                sort == RomBrowserSortMode::NameAscending
                    ? RomBrowserSortMode::NameDescending
                    : RomBrowserSortMode::NameAscending);
            _dirty = true;
            break;
        }
        case ItemStatusBar:
            _viewModel->ToggleShowStatusBar();
            _dirty = true;
            break;
        case ItemBootSplash:
            _viewModel->ToggleShowSplash();
            _dirty = true;
            break;
        case ItemUiSfx:
            _viewModel->ToggleUiSfxEnabled();
            _dirty = true;
            break;
        case ItemStartupFolder:
        {
            const char* defFolder = _viewModel->GetDefaultFolder();
            const char* curFolder = stripDrive(_viewModel->GetCurrentFolderPath());
            if (defFolder != nullptr && defFolder[0] != '\0' && strcasecmp(defFolder, curFolder) == 0)
                _viewModel->ClearDefaultFolder();
            else if (delta < 0)
                _viewModel->ClearDefaultFolder();
            else
                _viewModel->SetCurrentFolderAsDefault();
            _dirty = true;
            break;
        }
        case ItemInGameExit:
        {
            int idx = findExitComboIndex(_viewModel->GetExitComboKeys());
            idx = (idx + delta + 6) % 6;
            _viewModel->SetExitComboKeys(sExitCombos[idx].mask);
            _dirty = true;
            break;
        }
        case ItemGameLanguage:
        {
            int idx = findGameLanguageIndex(_viewModel->GetGameLanguage());
            idx = (idx + delta + 7) % 7;
            _viewModel->SetGameLanguage(sGameLanguages[idx].code);
            _dirty = true;
            break;
        }
        default:
            break;
    }
}

void DisplaySettingsBottomSheetView::ActivateItem(int itemIdx, int tapX)
{
    int delta = (tapX >= VALUE_LABEL_X && tapX < VALUE_LABEL_X + 52) ? -1 : 1;
    switch (itemIdx)
    {
        case ItemAppearance:
            _viewModel->ToggleAppearance();
            break;
        case ItemLayout:
        case ItemSorting:
        case ItemInGameExit:
        case ItemGameLanguage:
            AdjustItem(itemIdx, delta);
            break;
        case ItemStatusBar:
            _viewModel->ToggleShowStatusBar();
            _dirty = true;
            break;
        case ItemBootSplash:
            _viewModel->ToggleShowSplash();
            _dirty = true;
            break;
        case ItemUiSfx:
            _viewModel->ToggleUiSfxEnabled();
            _dirty = true;
            break;
        case ItemStartupFolder:
        {
            const char* defFolder = _viewModel->GetDefaultFolder();
            const char* curFolder = stripDrive(_viewModel->GetCurrentFolderPath());
            if (defFolder != nullptr && defFolder[0] != '\0' && strcasecmp(defFolder, curFolder) == 0)
                _viewModel->ClearDefaultFolder();
            else
                _viewModel->SetCurrentFolderAsDefault();
            _dirty = true;
            break;
        }
        default:
            break;
    }
}

void DisplaySettingsBottomSheetView::Update()
{
    BottomSheetView::Update();

    _titleLabel->SetPosition(TITLE_LABEL_X, _position.y + TITLE_LABEL_Y);
    _pageLabel->SetPosition(PAGE_LABEL_X, _position.y + PAGE_LABEL_Y);
    _hintLabel->SetPosition(HINT_LABEL_X, _position.y + HINT_LABEL_Y);

    for (int i = 0; i < VISIBLE_ROWS; i++)
    {
        int rowY = _position.y + LIST_Y + i * ROW_HEIGHT;
        _nameLabels[i]->SetPosition(NAME_LABEL_X, rowY + 4);
        _valueLabels[i]->SetPosition(VALUE_LABEL_X, rowY + 4);
    }

    if (_dirty)
    {
        RefreshVisibleRows();
    }
}

void DisplaySettingsBottomSheetView::Draw(GraphicsContext& graphicsContext)
{
    graphicsContext.SetClipArea(GetBounds());
    u32 oldPrio = graphicsContext.SetPriority(1);
    {
        auto backColor = _materialColorScheme->GetColor(md::sys::color::surfaceContainerLow);
        auto selectedBg = RgbMixer::Lerp(backColor, _materialColorScheme->onSurface, 12, 100);

        int selectedVisible = _selectedIndex - _scrollOffset;
        if (selectedVisible >= 0 && selectedVisible < VISIBLE_ROWS && _selectorVramOffset != 0)
        {
            int barY = _position.y + LIST_Y + selectedVisible * ROW_HEIGHT - 1;
            if (graphicsContext.IsVisible(Rectangle(LIST_X, barY, LIST_WIDTH, 24)))
            {
                u32 selectorPaletteRow = graphicsContext.GetPaletteManager().AllocRow(
                    GradientPalette(selectedBg, selectedBg), barY, barY + 24);
                auto selectorOam = graphicsContext.GetOamManager().AllocOams(4);
                OamBuilder::OamWithSize<64, 32>(LIST_X, barY, _selectorVramOffset >> 7)
                    .WithPalette16(selectorPaletteRow)
                    .WithPriority(graphicsContext.GetPriority())
                    .Build(selectorOam[0]);
                OamBuilder::OamWithSize<64, 32>(LIST_X + 64, barY, _selectorVramOffset >> 7)
                    .WithPalette16(selectorPaletteRow)
                    .WithPriority(graphicsContext.GetPriority())
                    .Build(selectorOam[1]);
                OamBuilder::OamWithSize<64, 32>(LIST_X + 128, barY, _selectorVramOffset >> 7)
                    .WithPalette16(selectorPaletteRow)
                    .WithPriority(graphicsContext.GetPriority())
                    .Build(selectorOam[2]);
                OamBuilder::OamWithSize<64, 32>(LIST_X + 160, barY, _selectorVramOffset >> 7)
                    .WithPalette16(selectorPaletteRow)
                    .WithPriority(graphicsContext.GetPriority())
                    .Build(selectorOam[3]);
            }
        }

        _titleLabel->SetBackgroundColor(backColor);
        _titleLabel->SetForegroundColor(_materialColorScheme->onSurface);
        _pageLabel->SetBackgroundColor(backColor);
        _pageLabel->SetForegroundColor(_materialColorScheme->primary);
        _hintLabel->SetBackgroundColor(backColor);
        _hintLabel->SetForegroundColor(_materialColorScheme->onSurfaceVariant);

        for (int i = 0; i < VISIBLE_ROWS; i++)
        {
            int itemIdx = _scrollOffset + i;
            bool isSelected = (itemIdx == _selectedIndex);
            auto rowBg = isSelected ? selectedBg : backColor;

            _nameLabels[i]->SetBackgroundColor(rowBg);
            _nameLabels[i]->SetForegroundColor(
                isSelected ? _materialColorScheme->onSurface : _materialColorScheme->onSurfaceVariant);

            _valueLabels[i]->SetBackgroundColor(rowBg);
            _valueLabels[i]->SetForegroundColor(
                IsItemValueAccent(itemIdx)
                    ? _materialColorScheme->primary
                    : _materialColorScheme->onSurfaceVariant);
        }

        BottomSheetView::Draw(graphicsContext);
    }
    graphicsContext.SetPriority(oldPrio);
    graphicsContext.ResetClipArea();
}

bool DisplaySettingsBottomSheetView::HandleInput(
    const InputProvider& inputProvider, FocusManager& focusManager)
{
    if (inputProvider.Triggered(InputKey::B) || inputProvider.Triggered(InputKey::Start))
    {
        _viewModel->Close();
        return true;
    }
    else if (inputProvider.Triggered(InputKey::A))
    {
        ActivateItem(_selectedIndex);
        return true;
    }
    else if (inputProvider.Triggered(InputKey::X))
    {
        if (_selectedIndex == ItemStartupFolder)
        {
            _viewModel->ClearDefaultFolder();
            _dirty = true;
            return true;
        }
    }
    return false;
}

SharedPtr<View> DisplaySettingsBottomSheetView::MoveFocus(const SharedPtr<View>& currentFocus,
    FocusMoveDirection direction, View* source)
{
    if (direction == FocusMoveDirection::Up)
    {
        _selectedIndex = (_selectedIndex - 1 + ITEM_COUNT) % ITEM_COUNT;
        EnsureSelectionVisible();
        UiSfx::Play(UiSfx::Sound::Move);
        _dirty = true;
    }
    else if (direction == FocusMoveDirection::Down)
    {
        _selectedIndex = (_selectedIndex + 1) % ITEM_COUNT;
        EnsureSelectionVisible();
        UiSfx::Play(UiSfx::Sound::Move);
        _dirty = true;
    }
    else if (direction == FocusMoveDirection::Left)
    {
        AdjustItem(_selectedIndex, -1);
    }
    else if (direction == FocusMoveDirection::Right)
    {
        AdjustItem(_selectedIndex, 1);
    }
    return nullptr;
}

void DisplaySettingsBottomSheetView::HandlePenDown(const Point& touchPoint, FocusManager& focusManager)
{
    if (GetBounds().Contains(touchPoint))
    {
        _touchDown = true;
        _touchDragging = false;
        _touchStartPoint = touchPoint;
        _touchStartScrollOffset = _scrollOffset;
        return;
    }
    _touchDown = false;
    BottomSheetView::HandlePenDown(touchPoint, focusManager);
}

void DisplaySettingsBottomSheetView::HandlePenMove(const Point& touchPoint, FocusManager& focusManager)
{
    if (_touchDown)
    {
        int dy = touchPoint.y - _touchStartPoint.y;
        if (dy < -12 || dy > 12)
        {
            _touchDragging = true;
        }
        if (_touchDragging)
        {
            int newOffset = std::clamp(_touchStartScrollOffset - (dy / ROW_HEIGHT), 0, ITEM_COUNT - VISIBLE_ROWS);
            if (newOffset != _scrollOffset)
            {
                _scrollOffset = newOffset;
                if (_selectedIndex < _scrollOffset)
                    _selectedIndex = _scrollOffset;
                else if (_selectedIndex >= _scrollOffset + VISIBLE_ROWS)
                    _selectedIndex = _scrollOffset + VISIBLE_ROWS - 1;
                _dirty = true;
            }
        }
        return;
    }
    BottomSheetView::HandlePenMove(touchPoint, focusManager);
}

void DisplaySettingsBottomSheetView::HandlePenUp(const Point& lastTouchPoint, FocusManager& focusManager)
{
    if (_touchDown)
    {
        bool wasDragging = _touchDragging;
        _touchDown = false;
        _touchDragging = false;

        if (!wasDragging && GetBounds().Contains(lastTouchPoint))
        {
            int localY = lastTouchPoint.y - _position.y;
            if (localY < LIST_Y && lastTouchPoint.x >= 150)
            {
                _scrollOffset = (_scrollOffset == 0) ? (ITEM_COUNT - VISIBLE_ROWS) : 0;
                _selectedIndex = _scrollOffset;
                UiSfx::Play(UiSfx::Sound::Move);
                _dirty = true;
            }
            else if (localY >= LIST_Y && localY < LIST_Y + VISIBLE_ROWS * ROW_HEIGHT)
            {
                int row = (localY - LIST_Y) / ROW_HEIGHT;
                int itemIdx = _scrollOffset + row;
                if (itemIdx >= 0 && itemIdx < ITEM_COUNT)
                {
                    _selectedIndex = itemIdx;
                    ActivateItem(itemIdx, lastTouchPoint.x);
                    _dirty = true;
                }
            }
        }
        return;
    }
    BottomSheetView::HandlePenUp(lastTouchPoint, focusManager);
}

void DisplaySettingsBottomSheetView::Close()
{
    _viewModel->Close();
}
