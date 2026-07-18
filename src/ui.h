#ifndef UI_H
#define UI_H

#include <ncurses.h>
#include "player.h"
#include "theme.h"
#include "playlist.h"
#include "equalizer.h"
#include "visualizer.h"
#include "library.h"

typedef struct {
    Player* player;
    Playlist* playlist;
    Equalizer* equalizer;
    Visualizer* visualizer;
    Library* library;
    Theme* theme;
    
    int running;
    int mode;               // 0 = normal, 1 = playlist, 2 = equalizer, 3 = library
    int selected_index;
    int scroll_offset;
    
    // Dimensions
    int screen_width;
    int screen_height;
    
    // États d'affichage
    int show_visualizer;
    int show_equalizer;
    int show_playlist;
    int show_library;
} UI;

UI* ui_init(void);
void ui_free(UI* ui);
void ui_run(UI* ui);
void ui_handle_input(UI* ui, int key);
void ui_render(UI* ui);
void ui_render_header(UI* ui);
void ui_render_player(UI* ui);
void ui_render_playlist(UI* ui);
void ui_render_equalizer(UI* ui);
void ui_render_visualizer(UI* ui);
void ui_render_library(UI* ui);
void ui_render_status_bar(UI* ui);
void ui_render_controls(UI* ui);

// Callbacks
void ui_on_track_change(void* data);
void ui_on_position_change(void* data);

#endif