#include "player.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <math.h>

// ============================================================================
// INITIALISATION ET NETTOYAGE
// ============================================================================

Player* player_init(void) {
    Player* player = malloc(sizeof(Player));
    if (!player) return NULL;
    
    // Initialiser mpg123
    mpg123_init();
    
    // Initialiser ao
    ao_initialize();
    
    // Format audio
    ao_sample_format format;
    memset(&format, 0, sizeof(format));
    format.bits = 16;
    format.rate = 44100;
    format.channels = 2;
    format.byte_format = AO_FMT_NATIVE;
    
    player->format = format;
    player->mh = NULL;
    player->device = NULL;
    player->current_track = NULL;
    player->state = PLAYER_STOPPED;
    player->volume = 0.8;
    player->position = 0.0;
    player->current_time = 0;
    player->duration = 0;
    player->running = 0;
    player->paused = 0;
    player->on_track_change = NULL;
    player->on_position_change = NULL;
    player->callback_data = NULL;
    
    return player;
}

void player_free(Player* player) {
    if (!player) return;
    
    player_stop(player);
    
    if (player->mh) {
        mpg123_close(player->mh);
        mpg123_delete(player->mh);
        player->mh = NULL;
    }
    
    if (player->current_track) {
        if (player->current_track->file_path) free(player->current_track->file_path);
        if (player->current_track->title) free(player->current_track->title);
        if (player->current_track->artist) free(player->current_track->artist);
        if (player->current_track->album) free(player->current_track->album);
        free(player->current_track);
        player->current_track = NULL;
    }
    
    mpg123_exit();
    ao_shutdown();
    
    free(player);
}

// ============================================================================
// CHARGEMENT D'UN FICHIER
// ============================================================================

int player_load(Player* player, const char* filename) {
    if (!player || !filename) return -1;
    
    // Arrêter la lecture en cours
    player_stop(player);
    
    // Libérer l'ancien handle
    if (player->mh) {
        mpg123_close(player->mh);
        mpg123_delete(player->mh);
        player->mh = NULL;
    }
    
    // Créer un nouveau handle
    int err = mpg123_init();
    if (err != MPG123_OK) return -1;
    
    player->mh = mpg123_new(NULL, &err);
    if (!player->mh) return -1;
    
    // Ouvrir le fichier
    err = mpg123_open(player->mh, filename);
    if (err != MPG123_OK) {
        mpg123_delete(player->mh);
        player->mh = NULL;
        return -1;
    }
    
    // Obtenir les informations
    long rate;
    int channels, encoding;
    mpg123_getformat(player->mh, &rate, &channels, &encoding);
    
    // Créer le track
    Track* track = malloc(sizeof(Track));
    track->file_path = strdup(filename);
    track->title = strdup("Titre inconnu");
    track->artist = strdup("Artiste inconnu");
    track->album = strdup("Album inconnu");
    track->sample_rate = rate;
    track->channels = channels;
    track->bitrate = 0;
    
    // Obtenir la durée
    off_t total_frames = mpg123_length(player->mh);
    if (total_frames > 0) {
        track->duration = (int)(total_frames / rate);
    } else {
        track->duration = 0;
    }
    
    // Extraire les tags ID3
    mpg123_id3v1* id3v1;
    mpg123_id3v2* id3v2;
    if (mpg123_id3(player->mh, &id3v1, &id3v2) == MPG123_OK) {
        if (id3v1) {
            if (id3v1->title) {
                free(track->title);
                track->title = strdup(id3v1->title);
            }
            if (id3v1->artist) {
                free(track->artist);
                track->artist = strdup(id3v1->artist);
            }
            if (id3v1->album) {
                free(track->album);
                track->album = strdup(id3v1->album);
            }
        }
    }
    
    // Libérer l'ancien track
    if (player->current_track) {
        if (player->current_track->file_path) free(player->current_track->file_path);
        if (player->current_track->title) free(player->current_track->title);
        if (player->current_track->artist) free(player->current_track->artist);
        if (player->current_track->album) free(player->current_track->album);
        free(player->current_track);
    }
    
    player->current_track = track;
    player->duration = track->duration;
    player->current_time = 0;
    player->position = 0.0;
    player->state = PLAYER_STOPPED;
    
    // Configurer le format de sortie
    player->format.rate = rate;
    player->format.channels = channels;
    
    // Ouvrir le périphérique audio
    ao_device* device = ao_open_live(ao_default_driver_id(), &player->format, NULL);
    if (!device) {
        mpg123_close(player->mh);
        mpg123_delete(player->mh);
        player->mh = NULL;
        return -1;
    }
    player->device = device;
    
    // Callback
    if (player->on_track_change) {
        player->on_track_change(player->callback_data);
    }
    
    return 0;
}

// ============================================================================
// THREAD DE LECTURE
// ============================================================================

static void* player_thread(void* arg) {
    Player* player = (Player*)arg;
    if (!player) return NULL;
    
    unsigned char* buffer;
    size_t buffer_size;
    int err;
    
    while (player->running) {
        if (player->paused) {
            usleep(100000);
            continue;
        }
        
        // Lire un frame
        err = mpg123_read(player->mh, &buffer, &buffer_size);
        if (err == MPG123_DONE) {
            // Fin du fichier
            player->state = PLAYER_STOPPED;
            if (player->on_position_change) {
                player->on_position_change(player->callback_data);
            }
            break;
        }
        
        if (err != MPG123_OK) {
            break;
        }
        
        // Appliquer le volume
        if (player->volume < 1.0) {
            short* samples = (short*)buffer;
            int count = buffer_size / sizeof(short);
            for (int i = 0; i < count; i++) {
                samples[i] = (short)(samples[i] * player->volume);
            }
        }
        
        // Jouer
        ao_play(player->device, (char*)buffer, buffer_size);
        
        // Mettre à jour la position
        off_t pos = mpg123_tell(player->mh);
        if (pos >= 0 && player->duration > 0) {
            player->current_time = (int)(pos / (player->format.rate));
            player->position = (float)player->current_time / player->duration;
            if (player->position > 1.0) player->position = 1.0;
            
            if (player->on_position_change) {
                player->on_position_change(player->callback_data);
            }
        }
    }
    
    return NULL;
}

// ============================================================================
// COMMANDES DE LECTURE
// ============================================================================

void player_play(Player* player) {
    if (!player) return;
    
    if (player->state == PLAYER_PAUSED) {
        player->paused = 0;
        player->state = PLAYER_PLAYING;
        return;
    }
    
    if (!player->mh || !player->current_track) return;
    
    // Réinitialiser la position
    mpg123_seek(player->mh, 0, SEEK_SET);
    player->current_time = 0;
    player->position = 0.0;
    player->running = 1;
    player->paused = 0;
    player->state = PLAYER_PLAYING;
    
    // Créer le thread
    pthread_create(&player->thread, NULL, player_thread, player);
}

void player_pause(Player* player) {
    if (!player) return;
    
    if (player->state == PLAYER_PLAYING) {
        player->paused = 1;
        player->state = PLAYER_PAUSED;
    } else if (player->state == PLAYER_PAUSED) {
        player->paused = 0;
        player->state = PLAYER_PLAYING;
    }
}

void player_stop(Player* player) {
    if (!player) return;
    
    player->running = 0;
    player->paused = 0;
    player->state = PLAYER_STOPPED;
    
    if (player->thread) {
        pthread_join(player->thread, NULL);
        player->thread = 0;
    }
    
    if (player->device) {
        ao_close(player->device);
        player->device = NULL;
    }
}

void player_seek(Player* player, float position) {
    if (!player || !player->mh || player->duration <= 0) return;
    
    if (position < 0) position = 0;
    if (position > 1) position = 1;
    
    int target_time = (int)(position * player->duration);
    int target_frame = target_time * player->format.rate;
    
    mpg123_seek(player->mh, target_frame, SEEK_SET);
    player->position = position;
    player->current_time = target_time;
    
    if (player->on_position_change) {
        player->on_position_change(player->callback_data);
    }
}

void player_set_volume(Player* player, float volume) {
    if (!player) return;
    
    if (volume < 0) volume = 0;
    if (volume > 1) volume = 1;
    player->volume = volume;
}

void player_next(Player* player) {
    // À implémenter avec la playlist
}

void player_prev(Player* player) {
    // À implémenter avec la playlist
}

const char* player_format_time(int seconds) {
    static char buffer[16];
    int minutes = seconds / 60;
    int secs = seconds % 60;
    snprintf(buffer, sizeof(buffer), "%02d:%02d", minutes, secs);
    return buffer;
}

void player_get_info(Player* player, char* buffer, int size) {
    if (!player || !player->current_track) {
        snprintf(buffer, size, "Aucun fichier chargé");
        return;
    }
    
    Track* track = player->current_track;
    snprintf(buffer, size, "%s - %s [%s]", 
             track->artist, track->title, track->album);
}