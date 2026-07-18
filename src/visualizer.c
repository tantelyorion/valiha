#include "visualizer.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

Visualizer* visualizer_init(void) {
    Visualizer* vis = malloc(sizeof(Visualizer));
    vis->type = VISUALIZER_BARS;
    vis->data = NULL;
    vis->data_size = 0;
    vis->history = calloc(100, sizeof(float));
    vis->history_size = 100;
    vis->frame = 0;
    return vis;
}

void visualizer_free(Visualizer* vis) {
    if (!vis) return;
    if (vis->data) free(vis->data);
    if (vis->history) free(vis->history);
    free(vis);
}

void visualizer_set_type(Visualizer* vis, VisualizerType type) {
    if (!vis) return;
    vis->type = type;
}

void visualizer_draw(Visualizer* vis, int y, int x, int width, int height, float* data, int size) {
    if (!vis || !data || size <= 0) return;
    
    vis->data = data;
    vis->data_size = size;
    
    // Mettre à jour l'historique
    float avg = 0;
    for (int i = 0; i < size && i < vis->history_size; i++) {
        avg += data[i];
    }
    avg /= size;
    
    for (int i = 0; i < vis->history_size - 1; i++) {
        vis->history[i] = vis->history[i + 1];
    }
    vis->history[vis->history_size - 1] = avg;
    vis->frame++;
    
    switch(vis->type) {
        case VISUALIZER_BARS:
            visualizer_draw_bars(vis, y, x, width, height);
            break;
        case VISUALIZER_WAVE:
            visualizer_draw_wave(vis, y, x, width, height);
            break;
        case VISUALIZER_SPECTRUM:
            visualizer_draw_spectrum(vis, y, x, width, height);
            break;
        case VISUALIZER_PARTICLES:
            visualizer_draw_particles(vis, y, x, width, height);
            break;
    }
}

void visualizer_draw_bars(Visualizer* vis, int y, int x, int width, int height) {
    if (!vis || !vis->data) return;
    
    int bars = width - 2;
    if (bars > 80) bars = 80;
    
    for (int i = 0; i < bars; i++) {
        int idx = (i * vis->data_size) / bars;
        float value = vis->data[idx];
        if (value < 0) value = 0;
        if (value > 1) value = 1;
        
        int bar_height = (int)(value * height);
        if (bar_height > height) bar_height = height;
        
        for (int h = 0; h < bar_height; h++) {
            // Dégradé du bas vers le haut
            float ratio = (float)h / height;
            int color = (int)(ratio * 3);
            switch(color) {
                case 0: attron(COLOR_PAIR(5)); break;
                case 1: attron(COLOR_PAIR(2)); break;
                case 2: attron(COLOR_PAIR(7)); break;
                default: attron(COLOR_PAIR(3)); break;
            }
            mvaddch(y + height - h - 1, x + i + 1, ' ');
            attroff(COLOR_PAIR(5));
            attroff(COLOR_PAIR(2));
            attroff(COLOR_PAIR(7));
            attroff(COLOR_PAIR(3));
        }
    }
}

void visualizer_draw_wave(Visualizer* vis, int y, int x, int width, int height) {
    if (!vis || !vis->history) return;
    
    int center = height / 2;
    int points = width - 2;
    
    for (int i = 0; i < points && i < vis->history_size; i++) {
        float value = vis->history[i];
        if (value < 0) value = 0;
        if (value > 1) value = 1;
        
        int pos = (int)(value * center);
        if (pos > center) pos = center;
        
        attron(COLOR_PAIR(2));
        mvaddch(y + center + pos, x + i + 1, '*');
        mvaddch(y + center - pos, x + i + 1, '*');
        attroff(COLOR_PAIR(2));
    }
}

void visualizer_draw_spectrum(Visualizer* vis, int y, int x, int width, int height) {
    // Similaire à bars mais avec des couleurs différentes
    if (!vis || !vis->data) return;
    
    int bands = width - 2;
    if (bands > 60) bands = 60;
    
    for (int i = 0; i < bands; i++) {
        int idx = (i * vis->data_size) / bands;
        float value = vis->data[idx] * 1.5;
        if (value > 1) value = 1;
        
        int bar_height = (int)(value * height);
        if (bar_height > height) bar_height = height;
        
        // Dégradé du bleu au violet
        attron(COLOR_PAIR(7));
        for (int h = 0; h < bar_height; h++) {
            mvaddch(y + height - h - 1, x + i + 1, ' ');
        }
        attroff(COLOR_PAIR(7));
    }
}

void visualizer_draw_particles(Visualizer* vis, int y, int x, int width, int height) {
    if (!vis || !vis->data) return;
    
    static float particles[50][2];
    static int init = 0;
    
    if (!init) {
        srand(time(NULL));
        for (int i = 0; i < 50; i++) {
            particles[i][0] = rand() % width;
            particles[i][1] = rand() % height;
        }
        init = 1;
    }
    
    float avg = 0;
    for (int i = 0; i < vis->data_size; i++) {
        avg += vis->data[i];
    }
    avg /= vis->data_size;
    
    int num_particles = (int)(avg * 50);
    if (num_particles < 10) num_particles = 10;
    
    for (int i = 0; i < num_particles && i < 50; i++) {
        // Mouvement
        particles[i][0] += (rand() % 3 - 1) * 0.5;
        particles[i][1] += (rand() % 3 - 1) * 0.5;
        
        if (particles[i][0] < 0) particles[i][0] = width - 1;
        if (particles[i][0] >= width) particles[i][0] = 0;
        if (particles[i][1] < 0) particles[i][1] = height - 1;
        if (particles[i][1] >= height) particles[i][1] = 0;
        
        attron(COLOR_PAIR(2));
        mvaddch(y + (int)particles[i][1], x + (int)particles[i][0], '·');
        attroff(COLOR_PAIR(2));
    }
}