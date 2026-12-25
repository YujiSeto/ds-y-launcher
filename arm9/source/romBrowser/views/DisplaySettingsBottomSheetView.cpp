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
#include "sharedMemory.h"
#include "sfx/UiSfx.h"
#include "DisplaySettingsBottomSheetView.h"

#define TITLE_LABEL_X       16
#define TITLE_LABEL_Y       10

#define PAGE_LABEL_X        160
#define PAGE_LABEL_Y        12

#define LIST_X              16
#define LIST_Y              30
#define LIST_WIDTH          224
#define ROW_HEIGHT          22
#define NAME_LABEL_X        22
#define VALUE_LABEL_X       128

#define HINT_LABEL_X        16
#define HINT_LABEL_Y        144

static constexpr RomBrowserLayout sLayouts[4] =
{
    RomBrowserLayout::HorizontalIconGrid,
    RomBrowserLayout::VerticalIconGrid,
    RomBrowserLayout::BannerList,
    RomBrowserLayout::CoverFlow
};

static constexpr const char* sLayoutNames[4] =
{
    "< Horiz. Grid >",
    "< Vert. Grid >",
    "< Banner List >",
    "< Cover Flow >"
};

static constexpr const char16_t* sItemNames[DisplaySettingsBottomSheetView::ITEM_COUNT] =
{
    u"Layout",
    u"Sorting",
    u"Theme",
    u"Boot Splash",
    u"UI Sound FX",
    u"Top Status Bar",
    u"Brightness",
    u"Startup Folder",
    u"Download Covers",
    u"PKMN-Chest"
};

DisplaySettingsBottomSheetView::DisplaySettingsBottomSheetView(
    DisplaySettingsViewModel* viewModel, const MaterialColorScheme* materialColorScheme,
    const IFontRepository* fontRepository, FocusManager* focusManager)
    : _viewModel(viewModel)
    , _materialColorScheme(materialColorScheme)
    , _focusManager(focusManager)
    , _titleLabel(Label2DView::CreateShared(140, 16, 24, fontRepository->GetFont(FontType::Medium11)))
    , _pageLabel(Label2DView::CreateShared(80, 16, 20, fontRepository->GetFont(FontType::Medium7_5)))
    , _hintLabel(Label2DView::CreateShared(224, 16, 64, fontRepository->GetFont(FontType::Medium7_5)))
{
    _titleLabel->SetText(u"Settings");
    _pageLabel->SetHorizontalAlignment(Alignment::End);
    _hintLabel->SetEllipsisStyle(LabelView::EllipsisStyle::Ellipsis);

    AddChildTail(_titleLabel.GetPointer());
    AddChildTail(_pageLabel.GetPointer());
    AddChildTail(_hintLabel.GetPointer());

    for (int i = 0; i < VISIBLE_ROWS; i++)
    {
        _nameLabels[i] = Label2DView::CreateShared(106, 16, 24, fontRepository->GetFont(FontType::Regular10));
        _nameLabels[i]->SetEllipsisStyle(LabelView::EllipsisStyle::Ellipsis);
        _valueLabels[i] = Label2DView::CreateShared(106, 16, 28, fontRepository->GetFont(FontType::Medium10));
        _valueLabels[i]->SetHorizontalAlignment(Alignment::End);
        _valueLabels[i]->SetEllipsisStyle(LabelView::EllipsisStyle::Ellipsis);
        AddChildTail(_nameLabels[i].GetPointer());
        AddChildTail(_valueLabels[i].GetPointer());
    }

    u16 status = SHARED_BACKLIGHT_STATUS;
    if (status & SHARED_BACKLIGHT_VALID)
    {
        _cachedBrightnessLevel = status & SHARED_BACKLIGHT_LEVEL_MASK;
        _cachedBrightnessMax = (status & SHARED_BACKLIGHT_MAX_MASK) >> SHARED_BACKLIGHT_MAX_SHIFT;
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
    char pageBuf[24];
    int first = _scrollOffset + 1;
    int last = _scrollOffset + VISIBLE_ROWS;
    if (_scrollOffset == 0)
        mini_snprintf(pageBuf, sizeof(pageBuf), "%d-%d / %d  v", first, last, ITEM_COUNT);
    else if (_scrollOffset >= ITEM_COUNT - VISIBLE_ROWS)
        mini_snprintf(pageBuf, sizeof(pageBuf), "^  %d-%d / %d", first, last, ITEM_COUNT);
    else
        mini_snprintf(pageBuf, sizeof(pageBuf), "^ %d-%d / %d v", first, last, ITEM_COUNT);
    _pageLabel->SetText(pageBuf);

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

    char buf[40];
    switch (itemIdx)
    {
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
            _valueLabels[visibleIdx]->SetText(sLayoutNames[idx]);
            break;
        }
        case ItemSorting:
        {
            auto sort = _viewModel->GetRomBrowserSortMode();
            _valueLabels[visibleIdx]->SetText(
                sort == RomBrowserSortMode::NameDescending ? u"< Name Z - A >" : u"< Name A - Z >");
            break;
        }
        case ItemTheme:
        {
            const char* theme = _viewModel->GetThemeName();
            mini_snprintf(buf, sizeof(buf), "%s >", (theme && theme[0]) ? theme : "material");
            _valueLabels[visibleIdx]->SetText(buf);
            break;
        }
        case ItemBootSplash:
        {
            _valueLabels[visibleIdx]->SetText(_viewModel->GetShowSplash() ? u"ON" : u"OFF");
            break;
        }
        case ItemUiSfx:
        {
            _valueLabels[visibleIdx]->SetText(_viewModel->GetUiSfxEnabled() ? u"ON" : u"OFF");
            break;
        }
        case ItemStatusBar:
        {
            _valueLabels[visibleIdx]->SetText(_viewModel->GetShowStatusBar() ? u"ON" : u"OFF");
            break;
        }
        case ItemBrightness:
        {
            if (_cachedBrightnessLevel >= 0)
            {
                mini_snprintf(buf, sizeof(buf), "< %d / %d >", _cachedBrightnessLevel + 1, _cachedBrightnessMax + 1);
                _valueLabels[visibleIdx]->SetText(buf);
            }
            else
            {
                _valueLabels[visibleIdx]->SetText(u"System");
            }
            break;
        }
        case ItemStartupFolder:
        {
            const char* defFolder = _viewModel->GetDefaultFolder();
            if (defFolder != nullptr && defFolder[0] != '\0')
            {
                _valueLabels[visibleIdx]->SetText(defFolder);
            }
            else
            {
                _valueLabels[visibleIdx]->SetText(u"Auto");
            }
            break;
        }
        case ItemDownloadCovers:
        {
            _valueLabels[visibleIdx]->SetText(u"Wi-Fi >");
            break;
        }
        case ItemPkmnChest:
        {
            _valueLabels[visibleIdx]->SetText(u"Launch >");
            break;
        }
        default:
        {
            _valueLabels[visibleIdx]->SetText(u"");
            break;
        }
    }
}

void DisplaySettingsBottomSheetView::UpdateHintForSelectedItem()
{
    switch (_selectedIndex)
    {
        case ItemLayout:
            _hintLabel->SetText(u"A / Left / Right: switch game view");
            break;
        case ItemSorting:
            _hintLabel->SetText(u"A / Left / Right: change sort order");
            break;
        case ItemTheme:
            _hintLabel->SetText(u"A / Tap: choose Light, Dark or custom theme");
            break;
        case ItemBootSplash:
            _hintLabel->SetText(u"Show minimalist Nintendo DS startup splash");
            break;
        case ItemUiSfx:
            _hintLabel->SetText(u"Play synthesized DSi-style menu sounds");
            break;
        case ItemStatusBar:
            _hintLabel->SetText(u"Show user, clock & battery on top screen");
            break;
        case ItemBrightness:
            _hintLabel->SetText(u"L/R or Left/Right (3DS: HOME+START+Up/Dn)");
            break;
        case ItemStartupFolder:
        {
            const char* cur = _viewModel->GetCurrentFolderPath();
            char buf[64];
            mini_snprintf(buf, sizeof(buf), "A: Set '%s'  |  X: Auto", (cur && cur[0]) ? cur : "/");
            _hintLabel->SetText(buf);
            break;
        }
        case ItemDownloadCovers:
            _hintLabel->SetText(u"Download boxart via Wi-Fi (TwilightBoxart)");
            break;
        case ItemPkmnChest:
            _hintLabel->SetText(u"Launch Pokemon Gen 3-5 save editor");
            break;
        default:
            _hintLabel->SetText(u"D-Pad: Navigate   A: Change   B: Close");
            break;
    }
}

bool DisplaySettingsBottomSheetView::IsItemValueAccent(int itemIdx) const
{
    switch (itemIdx)
    {
        case ItemTheme:
        case ItemDownloadCovers:
        case ItemPkmnChest:
            return true;
        case ItemBootSplash:
            return _viewModel->GetShowSplash();
        case ItemUiSfx:
            return _viewModel->GetUiSfxEnabled();
        case ItemStatusBar:
            return _viewModel->GetShowStatusBar();
        case ItemStartupFolder:
        {
            const char* def = _viewModel->GetDefaultFolder();
            return def != nullptr && def[0] != '\0';
        }
        default:
            return itemIdx == _selectedIndex;
    }
}

void DisplaySettingsBottomSheetView::EnsureSelectionVisible()
{
    if (_selectedIndex < _scrollOffset)
        _scrollOffset = _selectedIndex;
    else if (_selectedIndex >= _scrollOffset + VISIBLE_ROWS)
        _scrollOffset = _selectedIndex - VISIBLE_ROWS + 1;
}

void DisplaySettingsBottomSheetView::AdjustBrightness(int delta)
{
    u16 status = SHARED_BACKLIGHT_STATUS;
    if (!(status & SHARED_BACKLIGHT_VALID))
        return;

    int level = (_cachedBrightnessLevel >= 0) ? _cachedBrightnessLevel : (status & SHARED_BACKLIGHT_LEVEL_MASK);
    int maxLevel = (status & SHARED_BACKLIGHT_MAX_MASK) >> SHARED_BACKLIGHT_MAX_SHIFT;

    if (delta < 0 && level > 0)
        level--;
    else if (delta > 0 && level < maxLevel)
        level++;
    else if (delta == 0)
        level = (level + 1) % (maxLevel + 1);

    _cachedBrightnessLevel = level;
    _cachedBrightnessMax = maxLevel;
    SHARED_BACKLIGHT_REQ = SHARED_BACKLIGHT_REQ_FLAG | (u16)level;
    UiSfx::Play(UiSfx::Sound::Move);
    _dirty = true;
}

void DisplaySettingsBottomSheetView::AdjustItem(int itemIdx, int delta)
{
    switch (itemIdx)
    {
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
        case ItemBootSplash:
            _viewModel->ToggleShowSplash();
            _dirty = true;
            break;
        case ItemUiSfx:
            _viewModel->ToggleUiSfxEnabled();
            _dirty = true;
            break;
        case ItemStatusBar:
            _viewModel->ToggleShowStatusBar();
            _dirty = true;
            break;
        case ItemBrightness:
            AdjustBrightness(delta);
            break;
        case ItemStartupFolder:
        {
            const char* defFolder = _viewModel->GetDefaultFolder();
            const char* curFolder = _viewModel->GetCurrentFolderPath();
            if (defFolder != nullptr && defFolder[0] != '\0' && strcmp(defFolder, curFolder) == 0)
                _viewModel->ClearDefaultFolder();
            else if (delta < 0)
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

void DisplaySettingsBottomSheetView::ActivateItem(int itemIdx, int tapX)
{
    switch (itemIdx)
    {
        case ItemLayout:
        case ItemSorting:
        {
            int delta = (tapX >= VALUE_LABEL_X && tapX < VALUE_LABEL_X + 52) ? -1 : 1;
            AdjustItem(itemIdx, delta);
            break;
        }
        case ItemTheme:
            _viewModel->GotoSettingsScreen();
            break;
        case ItemBootSplash:
            _viewModel->ToggleShowSplash();
            _dirty = true;
            break;
        case ItemUiSfx:
            _viewModel->ToggleUiSfxEnabled();
            _dirty = true;
            break;
        case ItemStatusBar:
            _viewModel->ToggleShowStatusBar();
            _dirty = true;
            break;
        case ItemBrightness:
        {
            if (tapX >= VALUE_LABEL_X && tapX < VALUE_LABEL_X + 52)
                AdjustBrightness(-1);
            else if (tapX >= VALUE_LABEL_X + 52)
                AdjustBrightness(1);
            else
                AdjustBrightness(0);
            break;
        }
        case ItemStartupFolder:
        {
            const char* defFolder = _viewModel->GetDefaultFolder();
            const char* curFolder = _viewModel->GetCurrentFolderPath();
            if (defFolder != nullptr && defFolder[0] != '\0' && strcmp(defFolder, curFolder) == 0)
                _viewModel->ClearDefaultFolder();
            else
                _viewModel->SetCurrentFolderAsDefault();
            _dirty = true;
            break;
        }
        case ItemDownloadCovers:
            _viewModel->LaunchCoverDownloader();
            break;
        case ItemPkmnChest:
            _viewModel->LaunchPkmnChest();
            break;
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
        auto selectedBg = RgbMixer::Lerp(backColor, _materialColorScheme->onSurface, 10, 100);

        // Draw highlight bar behind the selected row (painter's order: drawn before child labels)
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
    else if (inputProvider.Triggered(InputKey::L) || inputProvider.Triggered(InputKey::R))
    {
        AdjustBrightness(inputProvider.Triggered(InputKey::L) ? -1 : 1);
        if (_cachedBrightnessLevel >= 0)
        {
            RefreshVisibleRows();
            char buf[56];
            mini_snprintf(buf, sizeof(buf), "Brightness: %d / %d  (3DS: HOME+START+Up/Dn)",
                _cachedBrightnessLevel + 1, _cachedBrightnessMax + 1);
            _hintLabel->SetText(buf);
        }
        return true;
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
                // Tap on header page counter flips between Page 1 (0..4) and Page 2 (5..9)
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
