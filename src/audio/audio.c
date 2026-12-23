/*
 * File: audio.c
 * Author: Josh Massarella
 * GitHub: https://github.com/Krazay17
 * Created: 2026-12-23
 *
 */
#include "sol/module/audio.h"

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include "sol/module/loader.h"
#include "sol/res/sound.h"

#include "sol/module/platform.h"

typedef struct SoundSlot
{
    ma_audio_buffer buffer;
    ma_sound        sound;
} SoundSlot;

typedef struct ToneSlot
{
    ma_waveform wave;
    ma_sound    sound;
} ToneSlot;

typedef struct
{
    ma_engine engine;
    SoundSlot slots[SOUNDKIND_COUNT];
    ToneSlot  tones[TONEKIND_COUNT];
} Ctx;

int Audio_Init(Audio *audio)
{
    Ctx *ctx = calloc(1, sizeof(Ctx));

    ma_result result;
    result = ma_engine_init(NULL, &ctx->engine);
    if (result != MA_SUCCESS)
    {
        return result; // Failed to initialize the engine.
    }

    audio->ctx = ctx;

    return 0;
}

void Audio_ReadySounds(Audio *audio, Loader *loader)
{
    Ctx *ctx = audio->ctx;

    // Build tones
    ma_uint32 sample_rate = ma_engine_get_sample_rate(&ctx->engine);
    ma_uint32 channels    = ma_engine_get_channels(&ctx->engine);

    ma_waveform_config conf =
        ma_waveform_config_init(ma_format_f32, channels, sample_rate, ma_waveform_type_sine, 0.2, 1000.0);
    ma_waveform_init(&conf, &ctx->tones[TONEKIND_SINE].wave);
    ma_sound_init_from_data_source(&ctx->engine, &ctx->tones[TONEKIND_SINE].wave, 0, 0,
                                   &ctx->tones[TONEKIND_SINE].sound);

    for (int i = 0; i < SOUNDKIND_COUNT; i++)
    {
        ma_audio_buffer_config conf = ma_audio_buffer_config_init(ma_format_f32, 2, loader->loaded_sounds[i].frames,
                                                                  loader->loaded_sounds[i].pcm, NULL);
        if (ma_audio_buffer_init(&conf, &ctx->slots[i].buffer) != MA_SUCCESS)
            continue;

        ma_sound_init_from_data_source(&ctx->engine, &ctx->slots[i].buffer, 0, 0, &ctx->slots[i].sound);
    }
}

void Audio_PlaySound(Audio *audio, u32 kind)
{
    Ctx *ctx = audio->ctx;
    
    if (!ma_sound_is_playing(&ctx->slots[kind].sound))
        ma_sound_start(&ctx->slots[kind].sound);
}

void Audio_PlayTone(Audio *audio, u32 kind, double freq)
{
    Ctx *ctx = audio->ctx;

    ma_waveform_set_frequency(&ctx->tones[kind].wave, freq);

    if (!ma_sound_is_playing(&ctx->tones[kind].sound))
        ma_sound_start(&ctx->tones[kind].sound);
}