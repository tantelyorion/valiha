#ifndef PLAYER_H
#define PLAYER_H

#include <pthread.h>
#include <mpg123.h>
#include <ao/ao.h>
#include <sndfile.h>

typedef enum {
    PLAYER_STOPPED,
    PLAYER_PLAYING,
    PLAYER_PAUSED
} PlayerState;

typedef struct {
    char* file_path;
    char* title;
    char* artist;
    char* album;
    int duration;           // en secondes
    int bitrate;
    int sample_rate;
    int channels;
} Track;

typedef struct {
    Track* current_track;
    PlayerState state;
    float volume;           // 0.0 - 1.0
    float position;         // 0.0 - 1.0
    int current_time;       // en secondes
    int duration;           // en secondes
    
    // Backend
    mpg123_handle* mh;
    ao_device* device;
    ao_sample_format format;
    pthread_t thread;
    int running;
    int paused;
    
    // Callbacks
    void (*on_track_change)(void*);
    void (*on_position_change)(void*);
    void* callback_data;
} Player;

Player* player_init(void);
void player_free(Player* player);
int player_load(Player* player, const char* filename);
void player_play(Player* player);
void player_pause(Player* player);
void player_stop(Player* player);
void player_seek(Player* player, float position);
void player_set_volume(Player* player, float volume);
void player_next(Player* player);
void player_prev(Player* player);
const char* player_format_time(int seconds);
void player_get_info(Player* player, char* buffer, int size);

#endif