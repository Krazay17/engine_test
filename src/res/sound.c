/*
 * File: sound.c
 * Author: Josh Massarella
 * GitHub: https://github.com/Krazay17
 * Created: 2026-12-23
 *
 */
#include "sol/res/sound.h"
#include "miniaudio.h"

void Sound_Parse(Sound *sound, const void *data, const size_t size)
{
    if (!sound || !data || (size == 0))
        return;

    ma_decoder_config decoder_config = ma_decoder_config_init(ma_format_f32, 2, 48000);
    ma_decoder        decoder;
    if (ma_decoder_init_memory(data, size, &decoder_config, &decoder) != MA_SUCCESS)
        return;

    ma_uint64 frames = 0;
    if (ma_decoder_get_length_in_pcm_frames(&decoder, &frames) == MA_SUCCESS && frames > 0)
    {
        float *pcm = malloc((size_t)frames * decoder.outputChannels * sizeof(float));
        if (pcm)
        {
            ma_uint64 read = 0;
            ma_decoder_read_pcm_frames(&decoder, pcm, frames, &read);
            sound->pcm         = pcm;
            sound->frames      = read;
            sound->channels    = decoder.outputChannels;
            sound->sample_rate = decoder.outputSampleRate;
        }
    }

    ma_decoder_uninit(&decoder);
}
