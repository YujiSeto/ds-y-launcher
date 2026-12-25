#include "common.h"
#include <nds/system.h>
#include <nds/arm9/cache.h>
#include <libtwl/dma/dmaNitro.h>
#include "core/Environment.h"
#include "core/mini-printf.h"
#include "rtcIpc.h"
#include "sharedMemory.h"
#include "gui/GraphicsContext.h"
#include "gui/IVramManager.h"
#include "gui/OamBuilder.h"
#include "gui/OamManager.h"
#include "gui/VramContext.h"
#include "gui/palette/GradientPalette.h"
#include "themes/material/MaterialColorScheme.h"
#include "themes/IFontRepository.h"
#include "battery1Icon.h"
#include "battery2Icon.h"
#include "battery3Icon.h"
#include "battery4Icon.h"
#include "batteryChargingIcon.h"
#include "DsiStatusBarView.h"

namespace
{
    inline u32 bcdToDec(u8 bcd)
    {
        return ((bcd >> 4) * 10u) + (bcd & 0x0Fu);
    }
}

DsiStatusBarView::DsiStatusBarView(
    const MaterialColorScheme* materialColorScheme,
    const IFontRepository* fontRepository)
    : _materialColorScheme(materialColorScheme)
    , _leftLabel(Label2DView::CreateShared(128, 16, 32, fontRepository->GetFont(FontType::Medium7_5)))
    , _clockLabel(Label2DView::CreateShared(96, 16, 24, fontRepository->GetFont(FontType::Medium7_5)))
{
    InitDefaultUserTitle();
    _leftLabel->SetEllipsisStyle(LabelView::EllipsisStyle::Ellipsis);
    _leftLabel->SetText(_defaultUserTitle);

    _clockLabel->SetHorizontalAlignment(Alignment::End);

    AddChildTail(_leftLabel.GetPointer());
    AddChildTail(_clockLabel.GetPointer());

    UpdateClock(true);
    UpdateBattery();
}

void DsiStatusBarView::InitDefaultUserTitle()
{
    DC_InvalidateRange(PersonalData, sizeof(PERSONAL_DATA));
    u32 nameLen = PersonalData->nameLen;
    if (nameLen > 10)
        nameLen = 10;

    u32 pos = 0;
    if (nameLen > 0)
    {
        for (u32 i = 0; i < nameLen; i++)
        {
            char16_t ch = static_cast<char16_t>(PersonalData->name[i]);
            if (ch == 0)
                break;
            _defaultUserTitle[pos++] = ch;
        }
    }

    if (pos == 0)
    {
        const char16_t* fallback = u"DS Y OS";
        while (*fallback && pos < 20)
            _defaultUserTitle[pos++] = *fallback++;
    }

    const char16_t* suffix = Environment::IsDsiMode() ? u"  |  DSi" : u"  |  DS";
    while (*suffix && pos < 27)
        _defaultUserTitle[pos++] = *suffix++;
    _defaultUserTitle[pos] = 0;
}

void DsiStatusBarView::SetModeTitle(const char16_t* modeTitle)
{
    if (_modeTitle == modeTitle)
        return;

    _modeTitle = modeTitle;
    if (_modeTitle && _modeTitle[0] != 0)
        _leftLabel->SetText(_modeTitle);
    else
        _leftLabel->SetText(_defaultUserTitle);
}

void DsiStatusBarView::InitVram(const VramContext& vramContext)
{
    ViewContainer::InitVram(vramContext);

    const auto objVramManager = vramContext.GetObjVramManager();
    if (objVramManager)
    {
        const unsigned int* iconTiles[5] =
        {
            battery1IconTiles,
            battery2IconTiles,
            battery3IconTiles,
            battery4IconTiles,
            batteryChargingIconTiles
        };
        const u32 iconLens[5] =
        {
            battery1IconTilesLen,
            battery2IconTilesLen,
            battery3IconTilesLen,
            battery4IconTilesLen,
            batteryChargingIconTilesLen
        };

        for (u32 i = 0; i < 5; i++)
        {
            _batteryVramOffsets[i] = objVramManager->Alloc(iconLens[i]);
            dma_ntrCopy32(3, iconTiles[i], objVramManager->GetVramAddress(_batteryVramOffsets[i]), iconLens[i]);
        }
    }
}

void DsiStatusBarView::UpdateClock(bool force)
{
    rtc_datetime_t dt;
    rtc_readDateTime(&dt);
    u8 hour = dt.time.hour;
    u8 minute = dt.time.minute;
    u8 day = dt.date.monthDay;
    if (!force && hour == _lastHour && minute == _lastMinute && day == _lastDay)
        return;

    _lastHour = hour;
    _lastMinute = minute;
    _lastDay = day;

    u32 monthDec = bcdToDec(dt.date.month);
    u32 dayDec = bcdToDec(dt.date.monthDay);
    u32 hourDec = bcdToDec(hour);
    u32 minDec = bcdToDec(minute);

    char buf[24];
    mini_snprintf(buf, sizeof(buf), "%02u/%02u  %02u:%02u", monthDec, dayDec, hourDec, minDec);
    _clockLabel->SetText(buf);
}

void DsiStatusBarView::UpdateBattery()
{
    u16 status = SHARED_BATTERY_STATUS;
    if (status & SHARED_BATTERY_VALID)
    {
        _batteryCharging = (status & SHARED_BATTERY_CHARGING) != 0;
        u8 bars = status & SHARED_BATTERY_LEVEL_MASK;
        if (bars < 1) bars = 1;
        if (bars > 4) bars = 4;
        _batteryBars = bars;
    }
}

void DsiStatusBarView::Update()
{
    _leftLabel->SetPosition(8, 3);
    _clockLabel->SetPosition(134, 3);

    if (++_clockPollCounter >= 30)
    {
        _clockPollCounter = 0;
        UpdateClock(false);
        UpdateBattery();
    }

    ViewContainer::Update();
}

void DsiStatusBarView::Draw(GraphicsContext& graphicsContext)
{
    if (!_visible)
        return;

    u32 oldPrio = graphicsContext.SetPriority(1);
    {
        const auto& bgColor = _materialColorScheme->inverseOnSurface;
        const auto& fgColor = _materialColorScheme->onSurfaceVariant;

        _leftLabel->SetBackgroundColor(bgColor);
        _leftLabel->SetForegroundColor(fgColor);
        _clockLabel->SetBackgroundColor(bgColor);
        _clockLabel->SetForegroundColor(fgColor);

        ViewContainer::Draw(graphicsContext);

        // Battery icon on top-right
        u32 iconIndex = _batteryCharging ? 4u : (u32)(_batteryBars - 1);
        Rgb<8, 8, 8> battColor = fgColor;
        if (_batteryCharging)
        {
            battColor = _materialColorScheme->primary;
        }
        else if (_batteryBars <= 1)
        {
            battColor = Rgb<8, 8, 8>(229, 72, 77);
        }

        u32 battPlttRow = graphicsContext.GetPaletteManager().AllocRow(
            GradientPalette(bgColor, battColor));
        auto oam = graphicsContext.GetOamManager().AllocOams(1);
        OamBuilder::OamWithSize<16, 16>(234, 1, _batteryVramOffsets[iconIndex] >> 7)
            .WithPalette16(battPlttRow)
            .WithPriority(graphicsContext.GetPriority())
            .Build(oam[0]);
    }
    graphicsContext.SetPriority(oldPrio);
}
