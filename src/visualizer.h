#ifndef VISUALIZER_H
#define VISUALIZER_H

#include <ncurses.h>

typedef enum {
    VISUALIZER_BARS,
    VISUALIZER_WAVE,
    VISUALIZER_SPECTRUM,
    VISUALIZER_PARTICLES
} VisualizerType;

typedef struct {
    VisualizerType type;
    float* data;
    int data_size;
    float* history;
    int history_size;
    int frame;
} Visualizer;

Visualizer* visualizer_init(void);
void visualizer_free(Visualizer* vis);
void visualizer_set_type(Visualizer* vis, VisualizerType type);
void visualizer_draw(Visualizer* vis, int y, int x, int width, int height, float* data, int size);
void visualizer_draw_bars(Visualizer* vis, int y, int x, int width, int height);
void visualizer_draw_wave(Visualizer* vis, int y, int x, int width, int height);
void visualizer_draw_spectrum(Visualizer* vis, int y, int x, int width, int height);
void visualizer_draw_particles(Visualizer* vis, int y, int x, int width, int height);

#endif