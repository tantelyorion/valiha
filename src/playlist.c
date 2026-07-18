#include "playlist.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

Playlist* playlist_init(void) {
    Playlist* playlist = malloc(sizeof(Playlist));
    playlist->head = NULL;
    playlist->tail = NULL;
    playlist->current = NULL;
    playlist->count = 0;
    playlist->current_index = -1;
    playlist->repeat_mode = 0;
    playlist->shuffle_mode = 0;
    return playlist;
}

void playlist_free(Playlist* playlist) {
    if (!playlist) return;
    
    PlaylistNode* node = playlist->head;
    while (node) {
        PlaylistNode* next = node->next;
        if (node->track) {
            if (node->track->file_path) free(node->track->file_path);
            if (node->track->title) free(node->track->title);
            if (node->track->artist) free(node->track->artist);
            if (node->track->album) free(node->track->album);
            free(node->track);
        }
        free(node);
        node = next;
    }
    free(playlist);
}

void playlist_add(Playlist* playlist, const char* filename) {
    if (!playlist || !filename) return;
    
    PlaylistNode* node = malloc(sizeof(PlaylistNode));
    node->track = malloc(sizeof(Track));
    node->track->file_path = strdup(filename);
    node->track->title = strdup("Titre inconnu");
    node->track->artist = strdup("Artiste inconnu");
    node->track->album = strdup("Album inconnu");
    node->track->duration = 0;
    node->track->bitrate = 0;
    node->track->sample_rate = 44100;
    node->track->channels = 2;
    node->next = NULL;
    node->prev = playlist->tail;
    
    if (playlist->tail) {
        playlist->tail->next = node;
    } else {
        playlist->head = node;
    }
    playlist->tail = node;
    playlist->count++;
    
    if (playlist->current_index == -1) {
        playlist->current = node;
        playlist->current_index = 0;
    }
}

void playlist_add_directory(Playlist* playlist, const char* dir) {
    if (!playlist || !dir) return;
    
    DIR* d = opendir(dir);
    if (!d) return;
    
    struct dirent* entry;
    struct stat st;
    char path[1024];
    
    while ((entry = readdir(d)) != NULL) {
        if (entry->d_name[0] == '.') continue;
        
        snprintf(path, sizeof(path), "%s/%s", dir, entry->d_name);
        stat(path, &st);
        
        if (S_ISDIR(st.st_mode)) {
            playlist_add_directory(playlist, path);
        } else {
            char* ext = strrchr(entry->d_name, '.');
            if (ext) {
                if (strcmp(ext, ".mp3") == 0 || strcmp(ext, ".wav") == 0 ||
                    strcmp(ext, ".flac") == 0 || strcmp(ext, ".ogg") == 0) {
                    playlist_add(playlist, path);
                }
            }
        }
    }
    closedir(d);
}

void playlist_remove(Playlist* playlist, int index) {
    if (!playlist || index < 0 || index >= playlist->count) return;
    
    PlaylistNode* node = playlist->head;
    for (int i = 0; i < index; i++) {
        node = node->next;
    }
    
    if (node->prev) {
        node->prev->next = node->next;
    } else {
        playlist->head = node->next;
    }
    
    if (node->next) {
        node->next->prev = node->prev;
    } else {
        playlist->tail = node->prev;
    }
    
    if (node == playlist->current) {
        playlist->current = node->next ? node->next : playlist->head;
        playlist->current_index = node->next ? index : 0;
    }
    
    if (node->track) {
        if (node->track->file_path) free(node->track->file_path);
        if (node->track->title) free(node->track->title);
        if (node->track->artist) free(node->track->artist);
        if (node->track->album) free(node->track->album);
        free(node->track);
    }
    free(node);
    playlist->count--;
}

void playlist_clear(Playlist* playlist) {
    if (!playlist) return;
    
    PlaylistNode* node = playlist->head;
    while (node) {
        PlaylistNode* next = node->next;
        if (node->track) {
            if (node->track->file_path) free(node->track->file_path);
            if (node->track->title) free(node->track->title);
            if (node->track->artist) free(node->track->artist);
            if (node->track->album) free(node->track->album);
            free(node->track);
        }
        free(node);
        node = next;
    }
    playlist->head = NULL;
    playlist->tail = NULL;
    playlist->current = NULL;
    playlist->count = 0;
    playlist->current_index = -1;
}

void playlist_next(Playlist* playlist) {
    if (!playlist || playlist->count == 0) return;
    
    if (playlist->shuffle_mode) {
        // Sélection aléatoire
        int index = rand() % playlist->count;
        playlist_play_at(playlist, index);
        return;
    }
    
    if (playlist->current) {
        if (playlist->current->next) {
            playlist->current = playlist->current->next;
            playlist->current_index++;
        } else if (playlist->repeat_mode == 1) {
            playlist->current = playlist->head;
            playlist->current_index = 0;
        }
    }
}

void playlist_prev(Playlist* playlist) {
    if (!playlist || playlist->count == 0) return;
    
    if (playlist->current) {
        if (playlist->current->prev) {
            playlist->current = playlist->current->prev;
            playlist->current_index--;
        } else if (playlist->repeat_mode == 1) {
            playlist->current = playlist->tail;
            playlist->current_index = playlist->count - 1;
        }
    }
}

void playlist_play_at(Playlist* playlist, int index) {
    if (!playlist || index < 0 || index >= playlist->count) return;
    
    PlaylistNode* node = playlist->head;
    for (int i = 0; i < index; i++) {
        node = node->next;
    }
    playlist->current = node;
    playlist->current_index = index;
}

void playlist_shuffle(Playlist* playlist) {
    if (!playlist) return;
    playlist->shuffle_mode = !playlist->shuffle_mode;
}

void playlist_set_repeat(Playlist* playlist, int mode) {
    if (!playlist) return;
    playlist->repeat_mode = mode;
}

void playlist_set_current(Playlist* playlist, Track* track) {
    if (!playlist || !track) return;
    
    PlaylistNode* node = playlist->head;
    int index = 0;
    while (node) {
        if (node->track == track) {
            playlist->current = node;
            playlist->current_index = index;
            return;
        }
        node = node->next;
        index++;
    }
}

int playlist_count(Playlist* playlist) {
    return playlist ? playlist->count : 0;
}

Track* playlist_get(Playlist* playlist, int index) {
    if (!playlist || index < 0 || index >= playlist->count) return NULL;
    
    PlaylistNode* node = playlist->head;
    for (int i = 0; i < index; i++) {
        node = node->next;
    }
    return node->track;
}

void playlist_save(Playlist* playlist, const char* filename) {
    if (!playlist || !filename) return;
    
    FILE* file = fopen(filename, "w");
    if (!file) return;
    
    PlaylistNode* node = playlist->head;
    while (node) {
        fprintf(file, "%s\n", node->track->file_path);
        node = node->next;
    }
    fclose(file);
}

void playlist_load(Playlist* playlist, const char* filename) {
    if (!playlist || !filename) return;
    
    FILE* file = fopen(filename, "r");
    if (!file) return;
    
    playlist_clear(playlist);
    
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\n")] = '\0';
        if (strlen(line) > 0) {
            playlist_add(playlist, line);
        }
    }
    fclose(file);
}