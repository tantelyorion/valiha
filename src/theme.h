#ifndef THEME_H
#define THEME_H

#include <stdint.h>
#include <ncurses.h>

typedef struct {
    // Interface
    uint32_t primary;       // #2F80FF
    uint32_t accent;        // #00D4FF
    uint32_t bg_primary;    // #080A0F
    uint32_t bg_surface;    // #161B22
    uint32_t bg_card;       // #1C2430
    uint32_t text_primary;  // #F5F7FA
    uint32_t text_secondary;// #8B95A9
    uint32_t text_muted;    // #586069
    uint32_t border;        // #2D333B
    uint32_t hover;         // #1C2430
    
    // Audio
    uint32_t wave_color;    // #00D4FF
    uint32_t progress_bar;  // #2F80FF
    uint32_t progress_bg;   // #2D333B
    uint32_t volume_bar;    // #4ECB71
    uint32_t volume_bg;     // #2D333B
    uint32_t equalizer_band;// #7B61FF
    
    // États
    uint32_t playing;       // #4ECB71
    uint32_t paused;        // #F5A623
    uint32_t stopped;       // #FF6B6B
    uint32_t selected;      // #2F80FF
    
    // Dimensions
    int sidebar_width;
    int playlist_height;
    int visualizer_height;
} Theme;

void theme_init(Theme* theme);
void theme_apply(Theme* theme);
void theme_color_pair(Theme* theme, int pair, uint32_t fg, uint32_t bg);
void theme_box(Theme* theme, int y, int x, int height, int width);
void theme_draw_progress_bar(Theme* theme, int y, int x, int width, float progress);
void theme_draw_volume_bar(Theme* theme, int y, int x, int width, float volume);

#endif