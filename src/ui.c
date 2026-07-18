#include "ui.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// ============================================================================
// INITIALISATION
// ============================================================================

UI* ui_init(void) {
    UI* ui = malloc(sizeof(UI));
    if (!ui) return NULL;
    
    ui->player = player_init();
    ui->playlist = playlist_init();
    ui->equalizer = equalizer_init();
    ui->visualizer = visualizer_init();
    ui->library = library_init();
    ui->theme = malloc(sizeof(Theme));
    theme_init(ui->theme);
    
    ui->running = 1;
    ui->mode = 0;
    ui->selected_index = 0;
    ui->scroll_offset = 0;
    ui->screen_width = 80;
    ui->screen_height = 24;
    ui->show_visualizer = 1;
    ui->show_equalizer = 1;
    ui->show_playlist = 1;
    ui->show_library = 0;
    
    // Initialiser ncurses
    initscr();
    raw();
    keypad(stdscr, TRUE);
    noecho();
    curs_set(0);
    start_color();
    use_default_colors();
    
    // Paires de couleurs
    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    init_pair(2, COLOR_CYAN, COLOR_BLACK);
    init_pair(3, COLOR_BLUE, COLOR_BLACK);
    init_pair(4, COLOR_RED, COLOR_BLACK);
    init_pair(5, COLOR_GREEN, COLOR_BLACK);
    init_pair(6, COLOR_YELLOW, COLOR_BLACK);
    init_pair(7, COLOR_MAGENTA, COLOR_BLACK);
    init_pair(8, COLOR_WHITE, COLOR_BLUE);
    
    // Callbacks
    player_set_callbacks(ui->player, ui_on_track_change, ui_on_position_change, ui);
    
    return ui;
}

void ui_free(UI* ui) {
    if (!ui) return;
    
    player_free(ui->player);
    playlist_free(ui->playlist);
    equalizer_free(ui->equalizer);
    visualizer_free(ui->visualizer);
    library_free(ui->library);
    if (ui->theme) free(ui->theme);
    
    endwin();
    free(ui);
}

// ============================================================================
// CALLBACKS
// ============================================================================

void ui_on_track_change(void* data) {
    UI* ui = (UI*)data;
    if (ui && ui->playlist) {
        playlist_set_current(ui->playlist, ui->player->current_track);
    }
}

void ui_on_position_change(void* data) {
    // Met à jour l'affichage
}

// ============================================================================
// BOUCLE PRINCIPALE
// ============================================================================

void ui_run(UI* ui) {
    if (!ui) return;
    
    while (ui->running) {
        getmaxyx(stdscr, ui->screen_height, ui->screen_width);
        ui_render(ui);
        
        int key = getch();
        ui_handle_input(ui, key);
    }
}

// ============================================================================
// GESTION DES ENTRÉES
// ============================================================================

void ui_handle_input(UI* ui, int key) {
    if (!ui) return;
    
    switch(key) {
        // Lecture
        case ' ':
            if (ui->player->state == PLAYER_PLAYING) {
                player_pause(ui->player);
            } else {
                player_play(ui->player);
            }
            break;
            
        case 's':
            player_stop(ui->player);
            break;
            
        case 'p':
            if (ui->player->state == PLAYER_PLAYING) {
                player_pause(ui->player);
            } else {
                player_play(ui->player);
            }
            break;
            
        case 'n':
            playlist_next(ui->playlist);
            break;
            
        case 'b':
            playlist_prev(ui->playlist);
            break;
            
        // Volume
        case '=':
        case '+':
            player_set_volume(ui->player, ui->player->volume + 0.05);
            break;
            
        case '-':
            player_set_volume(ui->player, ui->player->volume - 0.05);
            break;
            
        // Recherche
        case KEY_LEFT:
            player_seek(ui->player, ui->player->position - 0.02);
            break;
        case KEY_RIGHT:
            player_seek(ui->player, ui->player->position + 0.02);
            break;
            
        // Navigation
        case KEY_UP:
            if (ui->selected_index > 0) ui->selected_index--;
            break;
        case KEY_DOWN:
            if (ui->selected_index < playlist_count(ui->playlist) - 1) {
                ui->selected_index++;
            }
            break;
            
        case 10: // Enter
            playlist_play_at(ui->playlist, ui->selected_index);
            break;
            
        // Modes
        case '1':
            ui->mode = 0; // Normal
            break;
        case '2':
            ui->mode = 1; // Playlist
            break;
        case '3':
            ui->mode = 2; // Equalizer
            break;
        case '4':
            ui->mode = 3; // Library
            break;
            
        // Quitter
        case 'q':
        case 'Q':
            ui->running = 0;
            break;
            
        // Aide
        case '?':
            // Afficher l'aide
            break;
            
        default:
            break;
    }
}

// ============================================================================
// RENDU PRINCIPAL
// ============================================================================

void ui_render(UI* ui) {
    if (!ui) return;
    
    clear();
    
    int player_height = 8;
    int visualizer_height = ui->show_visualizer ? ui->theme->visualizer_height : 0;
    int equalizer_height = ui->show_equalizer ? 6 : 0;
    int playlist_height = ui->screen_height - player_height - visualizer_height - equalizer_height - 3;
    
    // En-tête
    ui_render_header(ui);
    
    // Visualiseur
    if (ui->show_visualizer) {
        ui_render_visualizer(ui);
    }
    
    // Égaliseur
    if (ui->show_equalizer) {
        ui_render_equalizer(ui);
    }
    
    // Playlist / Library
    if (ui->mode == 1) {
        ui_render_playlist(ui);
    } else if (ui->mode == 3) {
        ui_render_library(ui);
    }
    
    // Lecteur (contrôles + progression)
    ui_render_player(ui);
    
    // Barre de statut
    ui_render_status_bar(ui);
    
    refresh();
}

// ============================================================================
// RENDU DE L'EN-TÊTE
// ============================================================================

void ui_render_header(UI* ui) {
    if (!ui) return;
    
    attron(A_BOLD | COLOR_PAIR(3));
    mvprintw(0, 2, "🎵 Valiha Music Player");
    attroff(A_BOLD | COLOR_PAIR(3));
    
    // Mode actuel
    const char* modes[] = {"NORMAL", "PLAYLIST", "EQUALIZER", "LIBRARY"};
    attron(COLOR_PAIR(2));
    mvprintw(0, ui->screen_width - 20, "[%s]", modes[ui->mode]);
    attroff(COLOR_PAIR(2));
    
    // Séparateur
    attron(COLOR_PAIR(1));
    mvhline(1, 0, ACS_HLINE, ui->screen_width);
    attroff(COLOR_PAIR(1));
}

// ============================================================================
// RENDU DU LECTEUR
// ============================================================================

void ui_render_player(UI* ui) {
    if (!ui || !ui->player || !ui->player->current_track) return;
    
    int y = ui->screen_height - 6;
    Track* track = ui->player->current_track;
    
    // Titre et artiste
    attron(A_BOLD | COLOR_PAIR(7));
    mvprintw(y, 2, "🎵 %s", track->title);
    attroff(A_BOLD | COLOR_PAIR(7));
    
    attron(COLOR_PAIR(2));
    mvprintw(y + 1, 2, "   %s - %s", track->artist, track->album);
    attroff(COLOR_PAIR(2));
    
    // Durée
    char time_current[16], time_total[16];
    strcpy(time_current, player_format_time(ui->player->current_time));
    strcpy(time_total, player_format_time(ui->player->duration));
    
    attron(COLOR_PAIR(6));
    mvprintw(y + 2, 2, "%s", time_current);
    mvprintw(y + 2, ui->screen_width - 10, "%s", time_total);
    attroff(COLOR_PAIR(6));
    
    // Barre de progression
    theme_draw_progress_bar(ui->theme, y + 2, 10, ui->screen_width - 22, ui->player->position);
    
    // Contrôles
    const char* state_icon = "⏹";
    if (ui->player->state == PLAYER_PLAYING) state_icon = "▶";
    else if (ui->player->state == PLAYER_PAUSED) state_icon = "⏸";
    
    attron(A_BOLD | COLOR_PAIR(3));
    mvprintw(y + 3, 2, " %s ", state_icon);
    attroff(A_BOLD | COLOR_PAIR(3));
    
    attron(COLOR_PAIR(1));
    mvprintw(y + 3, 6, "⏮  ⏭  ⏹  ⏸  ▶");
    attroff(COLOR_PAIR(1));
    
    // Volume
    attron(COLOR_PAIR(2));
    mvprintw(y + 3, ui->screen_width - 15, "VOL:");
    attroff(COLOR_PAIR(2));
    theme_draw_volume_bar(ui->theme, y + 3, ui->screen_width - 10, 8, ui->player->volume);
    mvprintw(y + 3, ui->screen_width - 2, "%d%%", (int)(ui->player->volume * 100));
}

// ============================================================================
// RENDU DE LA PLAYLIST
// ============================================================================

void ui_render_playlist(UI* ui) {
    if (!ui || !ui->playlist) return;
    
    int y = 4;
    int count = playlist_count(ui->playlist);
    
    attron(A_BOLD | COLOR_PAIR(7));
    mvprintw(y++, 2, "📋 Playlist (%d titres)", count);
    attroff(A_BOLD | COLOR_PAIR(7));
    
    y++;
    
    int max_display = ui->screen_height - 14;
    int start = ui->scroll_offset;
    int end = start + max_display;
    if (end > count) end = count;
    
    for (int i = start; i < end; i++) {
        Track* track = playlist_get(ui->playlist, i);
        if (!track) continue;
        
        int is_current = (i == ui->playlist->current_index);
        int is_selected = (i == ui->selected_index);
        
        if (is_current) {
            attron(COLOR_PAIR(3));
            mvaddch(y, 2, '▶');
            attroff(COLOR_PAIR(3));
        } else {
            mvaddch(y, 2, ' ');
        }
        
        if (is_selected) {
            attron(A_REVERSE);
        }
        
        char line[80];
        snprintf(line, sizeof(line), "%3d. %s - %s", 
                 i + 1, track->artist, track->title);
        mvprintw(y, 4, "%-*s", ui->screen_width - 6, line);
        
        if (is_selected) {
            attroff(A_REVERSE);
        }
        y++;
    }
}

// ============================================================================
// RENDU DE L'ÉGALISEUR
// ============================================================================

void ui_render_equalizer(UI* ui) {
    if (!ui || !ui->equalizer) return;
    
    int y = 4;
    int x = 4;
    int width = ui->screen_width - 8;
    int band_width = width / EQUALIZER_BANDS;
    
    attron(A_BOLD | COLOR_PAIR(7));
    mvprintw(y++, x, "🎛️ Égaliseur 10 bandes");
    attroff(A_BOLD | COLOR_PAIR(7));
    
    y++;
    
    float* gains = equalizer_get_gains(ui->equalizer);
    
    for (int band = 0; band < EQUALIZER_BANDS; band++) {
        int bar_height = (int)((gains[band] + 12) * 2.5);
        if (bar_height < 0) bar_height = 0;
        if (bar_height > 10) bar_height = 10;
        
        int bx = x + band * band_width + band_width / 2;
        
        for (int h = 0; h < bar_height && h < 10; h++) {
            if (gains[band] >= 0) {
                attron(COLOR_PAIR(5)); // Vert
            } else {
                attron(COLOR_PAIR(3)); // Rouge
            }
            mvaddch(y + 9 - h, bx, ' ');
            attroff(COLOR_PAIR(5));
            attroff(COLOR_PAIR(3));
        }
        
        // Fréquence
        attron(COLOR_PAIR(6));
        mvprintw(y + 11, bx - 3, "%dHz", equalizer_get_frequency(band));
        attroff(COLOR_PAIR(6));
    }
}

// ============================================================================
// RENDU DU VISUALISEUR
// ============================================================================

void ui_render_visualizer(UI* ui) {
    if (!ui || !ui->visualizer) return;
    
    int y = 4;
    int height = ui->theme->visualizer_height;
    int width = ui->screen_width - 8;
    int x = 4;
    
    attron(A_BOLD | COLOR_PAIR(7));
    mvprintw(y++, x, "🌈 Visualiseur");
    attroff(A_BOLD | COLOR_PAIR(7));
    
    y++;
    
    // Vérifier si un son est en cours de lecture
    if (ui->player->state != PLAYER_PLAYING) {
        attron(COLOR_PAIR(6));
        mvprintw(y + height/2, x + width/2 - 10, "🎵 En attente de lecture...");
        attroff(COLOR_PAIR(6));
        return;
    }
    
    // Générer des données pour la visualisation
    float data[80];
    for (int i = 0; i < 80; i++) {
        // Simulation: valeurs aléatoires pour l'instant
        data[i] = (rand() % 100) / 100.0;
    }
    
    visualizer_draw(ui->visualizer, y, x, width, height, data, 80);
}

// ============================================================================
// RENDU DE LA BIBLIOTHÈQUE
// ============================================================================

void ui_render_library(UI* ui) {
    if (!ui || !ui->library) return;
    
    int y = 4;
    
    attron(A_BOLD | COLOR_PAIR(7));
    mvprintw(y++, 2, "📚 Bibliothèque musicale");
    attroff(A_BOLD | COLOR_PAIR(7));
    
    y++;
    
    // Afficher les dossiers
    char** dirs = library_get_directories(ui->library);
    int count = library_count(ui->library);
    
    for (int i = 0; i < count && i < 10; i++) {
        if (i == ui->selected_index - 1) {
            attron(A_REVERSE);
        }
        mvprintw(y++, 4, "📁 %s", dirs[i]);
        if (i == ui->selected_index - 1) {
            attroff(A_REVERSE);
        }
    }
}

// ============================================================================
// RENDU DE LA BARRE DE STATUT
// ============================================================================

void ui_render_status_bar(UI* ui) {
    if (!ui) return;
    
    attron(A_REVERSE);
    char status[128];
    
    if (ui->player->state == PLAYER_PLAYING) {
        snprintf(status, sizeof(status), " ▶ Lecture en cours | Volume: %d%% | %s", 
                 (int)(ui->player->volume * 100),
                 ui->player->current_track ? ui->player->current_track->title : "");
    } else if (ui->player->state == PLAYER_PAUSED) {
        snprintf(status, sizeof(status), " ⏸ En pause | Volume: %d%%", 
                 (int)(ui->player->volume * 100));
    } else {
        snprintf(status, sizeof(status), " ⏹ Arrêté | [Space] Lecture | [q] Quitter | [?] Aide");
    }
    
    mvprintw(ui->screen_height - 1, 0, "%-*s", ui->screen_width, status);
    attroff(A_REVERSE);
}

// ============================================================================
// RENDU DES CONTROLES
// ============================================================================

void ui_render_controls(UI* ui) {
    // Déjà intégré dans ui_render_player
}