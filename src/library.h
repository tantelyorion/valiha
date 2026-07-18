#ifndef LIBRARY_H
#define LIBRARY_H

typedef struct {
    char** directories;
    int count;
    char** tracks;
    int track_count;
} Library;

Library* library_init(void);
void library_free(Library* lib);
void library_add_directory(Library* lib, const char* path);
void library_scan(Library* lib);
int library_count(Library* lib);
char** library_get_directories(Library* lib);
char** library_get_tracks(Library* lib);
void library_save(Library* lib, const char* filename);
void library_load(Library* lib, const char* filename);

#endif