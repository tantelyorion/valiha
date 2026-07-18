#ifndef EQUALIZER_H
#define EQUALIZER_H

#define EQUALIZER_BANDS 10

typedef struct {
    float gains[EQUALIZER_BANDS];
    int frequencies[EQUALIZER_BANDS];
    int enabled;
} Equalizer;

Equalizer* equalizer_init(void);
void equalizer_free(Equalizer* eq);
void equalizer_set_gain(Equalizer* eq, int band, float gain);
float equalizer_get_gain(Equalizer* eq, int band);
float* equalizer_get_gains(Equalizer* eq);
int equalizer_get_frequency(int band);
void equalizer_reset(Equalizer* eq);
void equalizer_enable(Equalizer* eq, int enabled);

#endif