#pragma once
#include "BottomSheetView.h"
#include "gui/views/Label2DView.h"
#include "gui/FocusManager.h"

class IRomBrowserController;
class MaterialColorScheme;
class IFontRepository;

/// @brief Bottom sheet displayed when PKMN-Chest (.nds) cannot be found on the SD card.
class PkmnChestNotFoundBottomSheetView : public BottomSheetView
{
    SHARED_ONLY(PkmnChestNotFoundBottomSheetView)

public:
    void Update() override;
    void Draw(GraphicsContext& graphicsContext) override;
    bool HandleInput(const InputProvider& inputProvider, FocusManager& focusManager) override;
    void HandlePenUp(const Point& lastTouchPoint, FocusManager& focusManager) override;

    void Focus(FocusManager& focusManager) override
    {
        // Focus a child view whose GetParent() == this so FocusManager::Update() dispatches input
        focusManager.Focus(_titleLabel);
    }

protected:
    void Close() override;

private:
    IRomBrowserController* _romBrowserController;
    const MaterialColorScheme* _materialColorScheme;
    SharedPtr<Label2DView> _titleLabel;
    SharedPtr<Label2DView> _line1Label;
    SharedPtr<Label2DView> _path1Label;
    SharedPtr<Label2DView> _path2Label;
    SharedPtr<Label2DView> _hintLabel;

    PkmnChestNotFoundBottomSheetView(
        IRomBrowserController* romBrowserController,
        const MaterialColorScheme* materialColorScheme,
        const IFontRepository* fontRepository);
};
