#ifndef PLAYLIST_H
#define PLAYLIST_H

#include "player.h"

typedef struct PlaylistNode {
    Track* track;
    struct PlaylistNode* next;
    struct PlaylistNode* prev;
} PlaylistNode;

typedef struct {
    PlaylistNode* head;
    PlaylistNode* tail;
    PlaylistNode* current;
    int count;
    int current_index;
    int repeat_mode;        // 0 = none, 1 = all, 2 = one
    int shuffle_mode;
} Playlist;

Playlist* playlist_init(void);
void playlist_free(Playlist* playlist);
void playlist_add(Playlist* playlist, const char* filename);
void playlist_add_directory(Playlist* playlist, const char* dir);
void playlist_remove(Playlist* playlist, int index);
void playlist_clear(Playlist* playlist);
void playlist_next(Playlist* playlist);
void playlist_prev(Playlist* playlist);
void playlist_play_at(Playlist* playlist, int index);
void playlist_shuffle(Playlist* playlist);
void playlist_set_repeat(Playlist* playlist, int mode);
void playlist_set_current(Playlist* playlist, Track* track);
int playlist_count(Playlist* playlist);
Track* playlist_get(Playlist* playlist, int index);
void playlist_save(Playlist* playlist, const char* filename);
void playlist_load(Playlist* playlist, const char* filename);

#endif