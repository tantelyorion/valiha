#include "audio.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

AudioBackend* audio_init(void) {
    AudioBackend* audio = malloc(sizeof(AudioBackend));
    audio->device = NULL;
    audio->mh = NULL;
    audio->sndfile = NULL;
    audio->is_mp3 = 0;
    audio->is_wav = 0;
    
    // Initialiser mpg123
    mpg123_init();
    
    // Initialiser ao
    ao_initialize();
    
    return audio;
}

void audio_free(AudioBackend* audio) {
    if (!audio) return;
    
    audio_close(audio);
    
    if (audio->device) {
        ao_close(audio->device);
        audio->device = NULL;
    }
    
    mpg123_exit();
    ao_shutdown();
    
    free(audio);
}

int audio_open_mp3(AudioBackend* audio, const char* filename) {
    if (!audio) return -1;
    
    audio_close(audio);
    
    int err;
    audio->mh = mpg123_new(NULL, &err);
    if (!audio->mh) return -1;
    
    err = mpg123_open(audio->mh, filename);
    if (err != MPG123_OK) {
        mpg123_delete(audio->mh);
        audio->mh = NULL;
        return -1;
    }
    
    // Obtenir le format
    long rate;
    int channels, encoding;
    mpg123_getformat(audio->mh, &rate, &channels, &encoding);
    
    // Configurer le format de sortie
    audio->format.bits = 16;
    audio->format.rate = rate;
    audio->format.channels = channels;
    audio->format.byte_format = AO_FMT_NATIVE;
    
    audio->is_mp3 = 1;
    audio->is_wav = 0;
    
    // Ouvrir le périphérique
    audio->device = ao_open_live(ao_default_driver_id(), &audio->format, NULL);
    if (!audio->device) {
        mpg123_close(audio->mh);
        mpg123_delete(audio->mh);
        audio->mh = NULL;
        return -1;
    }
    
    return 0;
}

int audio_open_wav(AudioBackend* audio, const char* filename) {
    if (!audio) return -1;
    
    audio_close(audio);
    
    audio->sndfile = sf_open(filename, SFM_READ, &audio->sf_info);
    if (!audio->sndfile) return -1;
    
    audio->format.bits = 16;
    audio->format.rate = audio->sf_info.samplerate;
    audio->format.channels = audio->sf_info.channels;
    audio->format.byte_format = AO_FMT_NATIVE;
    
    audio->is_wav = 1;
    audio->is_mp3 = 0;
    
    audio->device = ao_open_live(ao_default_driver_id(), &audio->format, NULL);
    if (!audio->device) {
        sf_close(audio->sndfile);
        audio->sndfile = NULL;
        return -1;
    }
    
    return 0;
}

int audio_read(AudioBackend* audio, unsigned char** buffer, size_t* size) {
    if (!audio || !buffer || !size) return -1;
    
    if (audio->is_mp3 && audio->mh) {
        return mpg123_read(audio->mh, buffer, size);
    } else if (audio->is_wav && audio->sndfile) {
        // Lire des échantillons WAV
        short samples[4096];
        int count = sf_read_short(audio->sndfile, samples, 4096);
        if (count > 0) {
            *size = count * sizeof(short);
            *buffer = (unsigned char*)samples;
            return MPG123_OK;
        } else {
            return MPG123_DONE;
        }
    }
    
    return -1;
}

void audio_close(AudioBackend* audio) {
    if (!audio) return;
    
    if (audio->mh) {
        mpg123_close(audio->mh);
        mpg123_delete(audio->mh);
        audio->mh = NULL;
    }
    
    if (audio->sndfile) {
        sf_close(audio->sndfile);
        audio->sndfile = NULL;
    }
    
    if (audio->device) {
        ao_close(audio->device);
        audio->device = NULL;
    }
    
    audio->is_mp3 = 0;
    audio->is_wav = 0;
}

int audio_seek(AudioBackend* audio, double position) {
    if (!audio) return -1;
    
    if (audio->is_mp3 && audio->mh) {
        long rate = audio->format.rate;
        int channels = audio->format.channels;
        long target = (long)(position * rate * channels * 2);
        return mpg123_seek(audio->mh, target, SEEK_SET);
    } else if (audio->is_wav && audio->sndfile) {
        sf_count_t target = (sf_count_t)(position * audio->sf_info.samplerate);
        return sf_seek(audio->sndfile, target, SEEK_SET);
    }
    
    return -1;
}