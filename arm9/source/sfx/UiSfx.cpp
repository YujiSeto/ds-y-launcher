#include "common.h"
#include <math.h>
#include <nds/arm9/cache.h>
#include <libtwl/ipc/ipcFifoSystem.h>
#include <../../libtwl7/include/libtwl/sound/soundChannel.h>
#include "ipcChannels.h"
#include "soundIpcCommand.h"
#include "UiSfx.h"

#define UI_SFX_CHANNEL          2
#define UI_SFX_SAMPLE_RATE      16384
#define UI_SFX_TIMER            ((u16)(-(16756991 / UI_SFX_SAMPLE_RATE)))
#define UI_SFX_TWO_PI           6.2831853f

#define MOVE_SAMPLES            256
#define CONFIRM_SAMPLES         1280
#define BACK_SAMPLES            1024
#define LAUNCH_SAMPLES          2048

namespace
{
    struct alignas(32) SfxPlayCmdList
    {
        u32 cmdCount;
        u32 stopChannels;
        snd_ipc_cmd_setup_channel_t setup;
        u32 startChannels;
    };

    bool sInitialized = false;
    bool sEnabled = true;
    u32 sCmdSlot = 0;

    s16 sMoveSamples[MOVE_SAMPLES] alignas(32);
    s16 sConfirmSamples[CONFIRM_SAMPLES] alignas(32);
    s16 sBackSamples[BACK_SAMPLES] alignas(32);
    s16 sLaunchSamples[LAUNCH_SAMPLES] alignas(32);

    SfxPlayCmdList sCmdRing[4] alignas(32);

    inline s16 clampSample(float v)
    {
        if (v > 32767.0f) return 32767;
        if (v < -32768.0f) return -32768;
        return (s16)v;
    }

    void synthMove()
    {
        // Soft tactile Nintendo DSi cursor click
        for (u32 i = 0; i < MOVE_SAMPLES; i++)
        {
            float t = (float)i / (float)UI_SFX_SAMPLE_RATE;
            float attack = (i < 10) ? ((float)i / 10.0f) : 1.0f;
            float env = attack * expf(-t * 320.0f);
            float wave = 0.72f * sinf(UI_SFX_TWO_PI * 1240.0f * t)
                       + 0.28f * sinf(UI_SFX_TWO_PI * 2480.0f * t);
            sMoveSamples[i] = clampSample(wave * env * 13000.0f);
        }
        DC_FlushRange(sMoveSamples, sizeof(sMoveSamples));
    }

    void synthConfirm()
    {
        // Clean two-tone rising DSi chime (C6 -> G6)
        constexpr u32 split = 420;
        for (u32 i = 0; i < CONFIRM_SAMPLES; i++)
        {
            float sample = 0.0f;
            if (i < split)
            {
                float t = (float)i / (float)UI_SFX_SAMPLE_RATE;
                float attack = (i < 16) ? ((float)i / 16.0f) : 1.0f;
                float env = attack * expf(-t * 75.0f);
                sample = (0.8f * sinf(UI_SFX_TWO_PI * 1046.5f * t)
                        + 0.2f * sinf(UI_SFX_TWO_PI * 2093.0f * t)) * env;
            }
            else
            {
                float t = (float)(i - split) / (float)UI_SFX_SAMPLE_RATE;
                float attack = (i - split < 16) ? ((float)(i - split) / 16.0f) : 1.0f;
                float env = attack * expf(-t * 58.0f);
                sample = (0.82f * sinf(UI_SFX_TWO_PI * 1568.0f * t)
                        + 0.18f * sinf(UI_SFX_TWO_PI * 3136.0f * t)) * env;
            }
            sConfirmSamples[i] = clampSample(sample * 15500.0f);
        }
        DC_FlushRange(sConfirmSamples, sizeof(sConfirmSamples));
    }

    void synthBack()
    {
        // Gentle two-tone falling dismiss chime (A5 -> E5)
        constexpr u32 split = 360;
        for (u32 i = 0; i < BACK_SAMPLES; i++)
        {
            float sample = 0.0f;
            if (i < split)
            {
                float t = (float)i / (float)UI_SFX_SAMPLE_RATE;
                float attack = (i < 16) ? ((float)i / 16.0f) : 1.0f;
                float env = attack * expf(-t * 85.0f);
                sample = sinf(UI_SFX_TWO_PI * 880.0f * t) * env;
            }
            else
            {
                float t = (float)(i - split) / (float)UI_SFX_SAMPLE_RATE;
                float attack = (i - split < 16) ? ((float)(i - split) / 16.0f) : 1.0f;
                float env = attack * expf(-t * 70.0f);
                sample = sinf(UI_SFX_TWO_PI * 659.25f * t) * env;
            }
            sBackSamples[i] = clampSample(sample * 14500.0f);
        }
        DC_FlushRange(sBackSamples, sizeof(sBackSamples));
    }

    void synthLaunch()
    {
        // Classic bright DS/DSi launch arpeggio (C6 -> E6 -> G6 -> C7)
        constexpr float freqs[4] = { 1046.5f, 1318.5f, 1568.0f, 2093.0f };
        constexpr u32 step = 360;
        for (u32 i = 0; i < LAUNCH_SAMPLES; i++)
        {
            float sum = 0.0f;
            for (u32 n = 0; n < 4; n++)
            {
                u32 start = n * step;
                if (i >= start)
                {
                    u32 local = i - start;
                    float t = (float)local / (float)UI_SFX_SAMPLE_RATE;
                    float attack = (local < 18) ? ((float)local / 18.0f) : 1.0f;
                    float env = attack * expf(-t * (n == 3 ? 36.0f : 52.0f));
                    sum += 0.45f * sinf(UI_SFX_TWO_PI * freqs[n] * t) * env;
                }
            }
            sLaunchSamples[i] = clampSample(sum * 15000.0f);
        }
        DC_FlushRange(sLaunchSamples, sizeof(sLaunchSamples));
    }
}

void UiSfx::Initialize()
{
    if (sInitialized)
        return;

    synthMove();
    synthConfirm();
    synthBack();
    synthLaunch();
    sInitialized = true;
}

void UiSfx::SetEnabled(bool enabled)
{
    sEnabled = enabled;
}

bool UiSfx::IsEnabled()
{
    return sEnabled;
}

void UiSfx::Play(Sound sound)
{
    if (!sInitialized || !sEnabled)
        return;

    const void* src = nullptr;
    u32 byteLen = 0;
    u32 vol = 96;

    switch (sound)
    {
        case Sound::Move:
            src = sMoveSamples;
            byteLen = sizeof(sMoveSamples);
            vol = 74;
            break;
        case Sound::Confirm:
            src = sConfirmSamples;
            byteLen = sizeof(sConfirmSamples);
            vol = 96;
            break;
        case Sound::Back:
            src = sBackSamples;
            byteLen = sizeof(sBackSamples);
            vol = 90;
            break;
        case Sound::Launch:
            src = sLaunchSamples;
            byteLen = sizeof(sLaunchSamples);
            vol = 104;
            break;
    }

    auto& cmd = sCmdRing[sCmdSlot];
    sCmdSlot = (sCmdSlot + 1) & 3;

    const u32 chMask = (1u << UI_SFX_CHANNEL) << 8;
    cmd.cmdCount = 3;
    cmd.stopChannels = chMask | SND_IPC_CMD_STOP_CHANNELS;
    cmd.setup.cmd = SND_IPC_CMD_SETUP_CHANNEL;
    cmd.setup.channel = UI_SFX_CHANNEL;
    cmd.setup.sourceAddress = src;
    cmd.setup.timer = UI_SFX_TIMER;
    cmd.setup.loopStart = 0;
    cmd.setup.length = byteLen >> 2;
    cmd.setup.control = SOUNDCNT_VOLUME(vol) | SOUNDCNT_PAN(64) | SOUNDCNT_MODE_ONCE | SOUNDCNT_FORMAT_PCM16;
    cmd.startChannels = chMask | SND_IPC_CMD_START_CHANNELS;

    DC_FlushRange(&cmd, sizeof(cmd));
    ipc_sendFifoMessage(IPC_CHANNEL_SOUND, (u32)&cmd);
}
