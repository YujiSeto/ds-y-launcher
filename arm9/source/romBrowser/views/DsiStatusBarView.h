#pragma once
#include <array>
#include "core/SharedPtr.h"
#include "gui/views/ViewContainer.h"
#include "gui/views/Label2DView.h"

class MaterialColorScheme;
class IFontRepository;

/// @brief Nintendo DSi-inspired top screen status bar displaying DS user profile / view mode,
///        live RTC date & clock, and hardware battery status.
class DsiStatusBarView : public ViewContainer
{
    SHARED_ONLY(DsiStatusBarView)

public:
    void InitVram(const VramContext& vramContext) override;
    void Update() override;
    void Draw(GraphicsContext& graphicsContext) override;

    Rectangle GetBounds() const override
    {
        return Rectangle(0, 0, 256, 18);
    }

    void SetVisible(bool visible) { _visible = visible; }
    void SetModeTitle(const char16_t* modeTitle);

private:
    const MaterialColorScheme* _materialColorScheme;
    SharedPtr<Label2DView> _leftLabel;
    SharedPtr<Label2DView> _clockLabel;
    std::array<u32, 5> _batteryVramOffsets = { 0, 0, 0, 0, 0 };
    u32 _clockPollCounter = 0;
    u8 _lastMinute = 0xFF;
    u8 _lastDay = 0xFF;
    u8 _lastHour = 0xFF;
    u8 _batteryBars = 4;
    bool _batteryCharging = false;
    bool _visible = true;
    const char16_t* _modeTitle = nullptr;
    char16_t _defaultUserTitle[28] = { 0 };

    DsiStatusBarView(const MaterialColorScheme* materialColorScheme,
        const IFontRepository* fontRepository);

    void InitDefaultUserTitle();
    void UpdateClock(bool force);
    void UpdateBattery();
};
