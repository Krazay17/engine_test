#include "sol/module/audio.h"
#define MA_IMPLEMENTATION
#include "miniaudio.h"

#include "sol/module/loader.h"
#include "sol/res/sound.h"

typedef struct
{
    ma_engine engine;
    ma_device device;
    ma_sound *sounds;
} Ctx;

static void data_callback(ma_device *pDevice, void *pOutput, const void *pInput, ma_uint32 frameCount)
{
}

int Audio_Init(Audio *audio)
{
    Ctx *ctx = calloc(1, sizeof(Ctx));

    ma_device_config config  = ma_device_config_init(ma_device_type_playback);
    config.playback.format   = ma_format_f32; // Set to ma_format_unknown to use the device's native format.
    config.playback.channels = 2;             // Set to 0 to use the device's native channel count.
    config.sampleRate        = 48000;         // Set to 0 to use the device's native sample rate.
    config.dataCallback      = data_callback; // This function will be called when miniaudio needs more data.

    if (ma_device_init(NULL, &config, &ctx->device) != MA_SUCCESS)
    {
        return 1; // Failed to initialize the device.
    }

    ma_device_start(&ctx->device); // The device is sleeping by default so you'll need to start it manually.

    ma_result result;

    result = ma_engine_init(NULL, &ctx->engine);
    if (result != MA_SUCCESS)
    {
        return result; // Failed to initialize the engine.
    }

    audio->ctx = ctx;

    return 0;
}

void Audio_ReadySounds()
{
    
}

void Audio_PlaySound(Audio *audio, Loader *loader, SoundKind kind)
{
    Ctx *ctx = audio->ctx;
    // ma_sound_start();
}

