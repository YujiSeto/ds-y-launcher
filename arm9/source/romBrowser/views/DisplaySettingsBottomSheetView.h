#pragma once
#include <array>
#include "BottomSheetView.h"
#include "gui/views/Label2DView.h"
#include "IconButton2DView.h"
#include "../viewModels/DisplaySettingsViewModel.h"

class MaterialColorScheme;
class IFontRepository;

class DisplaySettingsBottomSheetView : public BottomSheetView
{
    SHARED_ONLY(DisplaySettingsBottomSheetView)

public:
    static constexpr int VISIBLE_ROWS = 5;
    static constexpr int ITEM_COUNT = 10;

    void InitVram(const VramContext& vramContext) override;
    void Update() override;
    void Draw(GraphicsContext& graphicsContext) override;
    bool HandleInput(const InputProvider& inputProvider, FocusManager& focusManager) override;
    SharedPtr<View> MoveFocus(const SharedPtr<View>& currentFocus,
        FocusMoveDirection direction, View* source) override;
    void HandlePenDown(const Point& touchPoint, FocusManager& focusManager) override;
    void HandlePenMove(const Point& touchPoint, FocusManager& focusManager) override;
    void HandlePenUp(const Point& lastTouchPoint, FocusManager& focusManager) override;

    void SetGraphics(const IconButton2DView::VramToken& iconButtonVramToken) { (void)iconButtonVramToken; }

    void Focus(FocusManager& focusManager) override
    {
        // Focus child label whose GetParent() == this so FocusManager dispatches input & D-Pad here
        focusManager.Focus(_titleLabel);
    }

protected:
    void Close() override;

private:
    enum SettingItem
    {
        ItemLayout = 0,
        ItemSorting,
        ItemTheme,
        ItemBootSplash,
        ItemUiSfx,
        ItemStatusBar,
        ItemBrightness,
        ItemStartupFolder,
        ItemDownloadCovers,
        ItemPkmnChest
    };

    DisplaySettingsViewModel* _viewModel;
    const MaterialColorScheme* _materialColorScheme;
    FocusManager* _focusManager;

    SharedPtr<Label2DView> _titleLabel;
    SharedPtr<Label2DView> _pageLabel;
    SharedPtr<Label2DView> _hintLabel;
    std::array<SharedPtr<Label2DView>, VISIBLE_ROWS> _nameLabels;
    std::array<SharedPtr<Label2DView>, VISIBLE_ROWS> _valueLabels;

    u32 _selectorVramOffset = 0;
    int _selectedIndex = 0;
    int _scrollOffset = 0;
    bool _dirty = true;
    int _cachedBrightnessLevel = -1;
    int _cachedBrightnessMax = 4;

    bool _touchDown = false;
    bool _touchDragging = false;
    Point _touchStartPoint = Point(0, 0);
    int _touchStartScrollOffset = 0;

    DisplaySettingsBottomSheetView(DisplaySettingsViewModel* viewModel,
        const MaterialColorScheme* materialColorScheme, const IFontRepository* fontRepository,
        FocusManager* focusManager);

    void RefreshVisibleRows();
    void RefreshRow(int visibleIdx, int itemIdx);
    void UpdateHintForSelectedItem();
    void AdjustItem(int itemIdx, int delta);
    void ActivateItem(int itemIdx, int tapX = -1);
    void AdjustBrightness(int delta);
    void EnsureSelectionVisible();
    bool IsItemValueAccent(int itemIdx) const;
};
