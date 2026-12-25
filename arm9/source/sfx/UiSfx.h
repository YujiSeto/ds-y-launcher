#pragma once
#include "common.h"

/// @brief Synthesized Nintendo DSi-inspired hardware UI sound effects played over ARM7 PCM channel 2.
class UiSfx
{
public:
    enum class Sound
    {
        Move,
        Confirm,
        Back,
        Launch
    };

    static void Initialize();
    static void SetEnabled(bool enabled);
    static bool IsEnabled();
    static void Play(Sound sound);
};
