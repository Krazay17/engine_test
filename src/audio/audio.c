/*
 * File: audio.c
 * Author: Josh Massarella
 * GitHub: https://github.com/Krazay17
 * Created: 2026-12-23
 *
 */
#include "sol/module/audio.h"

// #define MINIAUDIO_IMPLEMENTATION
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
    ma_device  device;
    ma_engine  engine;
    ma_encoder encoder;
    SoundSlot  slots[SOUNDKIND_COUNT];
    ToneSlot   tones[TONEKIND_COUNT];
} Ctx;

static void data_callback(ma_device *pDevice, void *pOutput, const void *pInput, ma_uint32 frameCount)
{
    ma_encoder *encoder = pDevice->pUserData;
    ma_encoder_write_pcm_frames(encoder, pInput, frameCount, NULL);
}

int Audio_Init(Audio *audio)
{
    if (!audio)
        return 1;

    Ctx *ctx = calloc(1, sizeof(Ctx));

    const char *file_path   = "output.wav";
    const u32   channels    = 2;
    const u32   sample_rate = 48000;

    ma_result result;

    // Encoder
    ma_encoder_config encoder_conf =
        ma_encoder_config_init(ma_encoding_format_wav, ma_format_f32, channels, sample_rate);
    result = ma_encoder_init_file(file_path, &encoder_conf, &ctx->encoder);
    if (result != MA_SUCCESS)
    {
        fprintf(stderr, "Could not initialize file %s\n", file_path);
        free(ctx);
        return result;
    }

    // Device Capture
    ma_device_config device_conf = ma_device_config_init(ma_device_type_capture);
    device_conf.capture.format   = encoder_conf.format;
    device_conf.capture.channels = encoder_conf.channels;
    device_conf.sampleRate       = encoder_conf.sampleRate;
    device_conf.dataCallback     = data_callback;
    device_conf.pUserData        = &ctx->encoder;
    result                       = ma_device_init(NULL, &device_conf, &ctx->device);
    if (result != MA_SUCCESS)
    {
        printf("Failed device init\n");
        free(ctx);
        return result;
    }
    result = ma_device_start(&ctx->device);
    if (result != MA_SUCCESS)
    {
        printf("Failed device start\n");
        free(ctx);
        return result;
    }

    // Engine
    ma_engine_config engine_conf = ma_engine_config_init();
    engine_conf.channels         = channels;
    engine_conf.sampleRate       = sample_rate;
    result                       = ma_engine_init(&engine_conf, &ctx->engine);
    if (result != MA_SUCCESS)
    {
        printf("Failed engine init\n");
        free(ctx);
        return result; // Failed to initialize the engine.
    }

    audio->ctx = ctx;

    return 0;
}

void Audio_Deinit(Audio *audio)
{
    if (!audio || !audio->ctx)
        return;

    Ctx *ctx = audio->ctx;
    ma_engine_uninit(&ctx->engine);
    free(ctx);
}

void Audio_ReadySounds(Audio *audio, Loader *loader)
{
    if (!audio || !audio->ctx)
        return;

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
        Sound                  sound = loader->loaded_sounds[i];
        ma_audio_buffer_config conf =
            ma_audio_buffer_config_init(ma_format_f32, sound.channels, sound.frames, sound.pcm, NULL);
        if (ma_audio_buffer_init(&conf, &ctx->slots[i].buffer) != MA_SUCCESS)
            continue;

        ma_sound_init_from_data_source(&ctx->engine, &ctx->slots[i].buffer, 0, 0, &ctx->slots[i].sound);
    }
}

void Audio_PlaySound(Audio *audio, u32 kind)
{
    if (!audio || !audio->ctx)
        return;

    Ctx *ctx = audio->ctx;

    if (!ma_sound_is_playing(&ctx->slots[kind].sound))
        ma_sound_start(&ctx->slots[kind].sound);
}

void Audio_PlayTone(Audio *audio, u32 kind, double freq)
{
    if (!audio || !audio->ctx)
        return;
    Ctx *ctx = audio->ctx;

    ma_waveform_set_frequency(&ctx->tones[kind].wave, freq);

    if (!ma_sound_is_playing(&ctx->tones[kind].sound))
        ma_sound_start(&ctx->tones[kind].sound);
}