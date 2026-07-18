#include "equalizer.h"
#include <stdlib.h>
#include <string.h>

Equalizer* equalizer_init(void) {
    Equalizer* eq = malloc(sizeof(Equalizer));
    
    // Fréquences standard: 31, 62, 125, 250, 500, 1k, 2k, 4k, 8k, 16k Hz
    eq->frequencies[0] = 31;
    eq->frequencies[1] = 62;
    eq->frequencies[2] = 125;
    eq->frequencies[3] = 250;
    eq->frequencies[4] = 500;
    eq->frequencies[5] = 1000;
    eq->frequencies[6] = 2000;
    eq->frequencies[7] = 4000;
    eq->frequencies[8] = 8000;
    eq->frequencies[9] = 16000;
    
    eq->enabled = 1;
    equalizer_reset(eq);
    
    return eq;
}

void equalizer_free(Equalizer* eq) {
    if (eq) free(eq);
}

void equalizer_set_gain(Equalizer* eq, int band, float gain) {
    if (!eq || band < 0 || band >= EQUALIZER_BANDS) return;
    
    if (gain < -12) gain = -12;
    if (gain > 12) gain = 12;
    eq->gains[band] = gain;
}

float equalizer_get_gain(Equalizer* eq, int band) {
    if (!eq || band < 0 || band >= EQUALIZER_BANDS) return 0;
    return eq->gains[band];
}

float* equalizer_get_gains(Equalizer* eq) {
    if (!eq) return NULL;
    return eq->gains;
}

int equalizer_get_frequency(int band) {
    static int freqs[EQUALIZER_BANDS] = {31, 62, 125, 250, 500, 1000, 2000, 4000, 8000, 16000};
    if (band < 0 || band >= EQUALIZER_BANDS) return 0;
    return freqs[band];
}

void equalizer_reset(Equalizer* eq) {
    if (!eq) return;
    for (int i = 0; i < EQUALIZER_BANDS; i++) {
        eq->gains[i] = 0;
    }
}

void equalizer_enable(Equalizer* eq, int enabled) {
    if (!eq) return;
    eq->enabled = enabled;
}