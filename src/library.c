#include "library.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

Library* library_init(void) {
    Library* lib = malloc(sizeof(Library));
    lib->directories = NULL;
    lib->count = 0;
    lib->tracks = NULL;
    lib->track_count = 0;
    return lib;
}

void library_free(Library* lib) {
    if (!lib) return;
    
    for (int i = 0; i < lib->count; i++) {
        if (lib->directories[i]) free(lib->directories[i]);
    }
    if (lib->directories) free(lib->directories);
    
    for (int i = 0; i < lib->track_count; i++) {
        if (lib->tracks[i]) free(lib->tracks[i]);
    }
    if (lib->tracks) free(lib->tracks);
    
    free(lib);
}

void library_add_directory(Library* lib, const char* path) {
    if (!lib || !path) return;
    
    lib->directories = realloc(lib->directories, sizeof(char*) * (lib->count + 1));
    lib->directories[lib->count] = strdup(path);
    lib->count++;
}

void library_scan(Library* lib) {
    if (!lib) return;
    
    // Nettoyer les anciens tracks
    for (int i = 0; i < lib->track_count; i++) {
        if (lib->tracks[i]) free(lib->tracks[i]);
    }
    if (lib->tracks) free(lib->tracks);
    lib->tracks = NULL;
    lib->track_count = 0;
    
    // Scanner chaque dossier
    for (int d = 0; d < lib->count; d++) {
        char path[1024];
        strcpy(path, lib->directories[d]);
        
        DIR* dir = opendir(path);
        if (!dir) continue;
        
        struct dirent* entry;
        struct stat st;
        char full_path[2048];
        
        while ((entry = readdir(dir)) != NULL) {
            if (entry->d_name[0] == '.') continue;
            
            snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name);
            stat(full_path, &st);
            
            if (S_ISREG(st.st_mode)) {
                char* ext = strrchr(entry->d_name, '.');
                if (ext) {
                    if (strcmp(ext, ".mp3") == 0 || strcmp(ext, ".wav") == 0 ||
                        strcmp(ext, ".flac") == 0 || strcmp(ext, ".ogg") == 0) {
                        lib->tracks = realloc(lib->tracks, sizeof(char*) * (lib->track_count + 1));
                        lib->tracks[lib->track_count] = strdup(full_path);
                        lib->track_count++;
                    }
                }
            } else if (S_ISDIR(st.st_mode)) {
                // Sous-dossier récursif
                // Dans la vraie implémentation, on utiliserait une fonction récursive
            }
        }
        closedir(dir);
    }
}

int library_count(Library* lib) {
    return lib ? lib->count : 0;
}

char** library_get_directories(Library* lib) {
    return lib ? lib->directories : NULL;
}

char** library_get_tracks(Library* lib) {
    return lib ? lib->tracks : NULL;
}

void library_save(Library* lib, const char* filename) {
    if (!lib || !filename) return;
    
    FILE* file = fopen(filename, "w");
    if (!file) return;
    
    for (int i = 0; i < lib->count; i++) {
        fprintf(file, "%s\n", lib->directories[i]);
    }
    fclose(file);
}

void library_load(Library* lib, const char* filename) {
    if (!lib || !filename) return;
    
    FILE* file = fopen(filename, "r");
    if (!file) return;
    
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\n")] = '\0';
        if (strlen(line) > 0) {
            library_add_directory(lib, line);
        }
    }
    fclose(file);
}