#ifndef AUDIO_H
#define AUDIO_H

#include <ao/ao.h>
#include <mpg123.h>
#include <sndfile.h>

typedef struct {
    ao_device* device;
    ao_sample_format format;
    mpg123_handle* mh;
    SNDFILE* sndfile;
    SF_INFO sf_info;
    int is_mp3;
    int is_wav;
} AudioBackend;

AudioBackend* audio_init(void);
void audio_free(AudioBackend* audio);
int audio_open_mp3(AudioBackend* audio, const char* filename);
int audio_open_wav(AudioBackend* audio, const char* filename);
int audio_read(AudioBackend* audio, unsigned char** buffer, size_t* size);
void audio_close(AudioBackend* audio);
int audio_seek(AudioBackend* audio, double position);

#endif