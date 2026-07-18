#include "theme.h"
#include <stdio.h>
#include <string.h>

void theme_init(Theme* theme) {
    // Interface
    theme->primary = 0x2F80FF;
    theme->accent = 0x00D4FF;
    theme->bg_primary = 0x080A0F;
    theme->bg_surface = 0x161B22;
    theme->bg_card = 0x1C2430;
    theme->text_primary = 0xF5F7FA;
    theme->text_secondary = 0x8B95A9;
    theme->text_muted = 0x586069;
    theme->border = 0x2D333B;
    theme->hover = 0x1C2430;
    
    // Audio
    theme->wave_color = 0x00D4FF;
    theme->progress_bar = 0x2F80FF;
    theme->progress_bg = 0x2D333B;
    theme->volume_bar = 0x4ECB71;
    theme->volume_bg = 0x2D333B;
    theme->equalizer_band = 0x7B61FF;
    
    // États
    theme->playing = 0x4ECB71;
    theme->paused = 0xF5A623;
    theme->stopped = 0xFF6B6B;
    theme->selected = 0x2F80FF;
    
    // Dimensions
    theme->sidebar_width = 30;
    theme->playlist_height = 12;
    theme->visualizer_height = 8;
}

void theme_apply(Theme* theme) {
    if (!theme) return;
    
    // Appliquer le fond
    attrset(COLOR_PAIR(1));
    attron(A_BOLD);
}

void theme_color_pair(Theme* theme, int pair, uint32_t fg, uint32_t bg) {
    // Convertir hex en RGB
    uint8_t r_fg = (fg >> 16) & 0xFF;
    uint8_t g_fg = (fg >> 8) & 0xFF;
    uint8_t b_fg = fg & 0xFF;
    uint8_t r_bg = (bg >> 16) & 0xFF;
    uint8_t g_bg = (bg >> 8) & 0xFF;
    uint8_t b_bg = bg & 0xFF;
    
    // Créer la paire de couleurs
    init_color(pair, r_fg * 1000 / 255, g_fg * 1000 / 255, b_fg * 1000 / 255);
    // Note: init_color nécessite des valeurs 0-1000
    // Mais ncurses standard ne supporte pas les couleurs 24-bit
    // On utilise les couleurs de base pour la compatibilité
    init_pair(pair, COLOR_WHITE, COLOR_BLACK);
}

void theme_box(Theme* theme, int y, int x, int height, int width) {
    if (!theme) return;
    
    attron(COLOR_PAIR(1));
    mvhline(y, x, ACS_HLINE, width);
    mvhline(y + height - 1, x, ACS_HLINE, width);
    mvvline(y, x, ACS_VLINE, height);
    mvvline(y, x + width - 1, ACS_VLINE, height);
    mvaddch(y, x, ACS_ULCORNER);
    mvaddch(y, x + width - 1, ACS_URCORNER);
    mvaddch(y + height - 1, x, ACS_LLCORNER);
    mvaddch(y + height - 1, x + width - 1, ACS_LRCORNER);
    attroff(COLOR_PAIR(1));
}

void theme_draw_progress_bar(Theme* theme, int y, int x, int width, float progress) {
    if (!theme) return;
    
    int filled = (int)(progress * width);
    if (filled > width) filled = width;
    if (filled < 0) filled = 0;
    
    attron(COLOR_PAIR(2));
    for (int i = 0; i < width; i++) {
        if (i < filled) {
            attron(COLOR_PAIR(3));
            mvaddch(y, x + i, ' ');
            attroff(COLOR_PAIR(3));
        } else {
            attron(COLOR_PAIR(4));
            mvaddch(y, x + i, ' ');
            attroff(COLOR_PAIR(4));
        }
    }
    attroff(COLOR_PAIR(2));
}

void theme_draw_volume_bar(Theme* theme, int y, int x, int width, float volume) {
    if (!theme) return;
    
    int filled = (int)(volume * width);
    if (filled > width) filled = width;
    if (filled < 0) filled = 0;
    
    for (int i = 0; i < width; i++) {
        if (i < filled) {
            attron(COLOR_PAIR(5));
            mvaddch(y, x + i, ' ');
            attroff(COLOR_PAIR(5));
        } else {
            attron(COLOR_PAIR(4));
            mvaddch(y, x + i, ' ');
            attroff(COLOR_PAIR(4));
        }
    }
}