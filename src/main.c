#include "ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>

static UI* global_ui = NULL;

void signal_handler(int sig) {
    if (sig == SIGINT || sig == SIGTERM) {
        if (global_ui) {
            global_ui->running = 0;
        }
        exit(0);
    }
}

void print_banner(void) {
    printf("\033[2J\033[H");
    printf("\033[38;2;47;128;255m");
    printf("╔════════════════════════════════════════════════════════════════╗\n");
    printf("║                                                                ║\n");
    printf("║   ██╗   ██╗ █████╗ ██╗     ██╗██╗  ██╗ █████╗                ║\n");
    printf("║   ██║   ██║██╔══██╗██║     ██║██║  ██║██╔══██╗               ║\n");
    printf("║   ██║   ██║███████║██║     ██║███████║███████║               ║\n");
    printf("║   ██║   ██║██╔══██║██║     ██║██╔══██║██╔══██║               ║\n");
    printf("║   ╚██████╔╝██║  ██║███████╗██║██║  ██║██║  ██║               ║\n");
    printf("║    ╚═════╝ ╚═╝  ╚═╝╚══════╝╚═╝╚═╝  ╚═╝╚═╝  ╚═╝               ║\n");
    printf("║                                                                ║\n");
    printf("║             Lecteur Audio - Mikea OS                          ║\n");
    printf("║           \"L'âme musicale de Mikea OS\"                        ║\n");
    printf("║                                                                ║\n");
    printf("╚════════════════════════════════════════════════════════════════╝\n");
    printf("\033[0m");
    printf("\nAppuyez sur une touche pour lancer le lecteur...");
    getchar();
}

int main(int argc, char* argv[]) {
    // Gestion des signaux
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    
    // Afficher la bannière
    print_banner();
    
    // Initialiser l'interface
    global_ui = ui_init();
    if (!global_ui) {
        printf("Erreur d'initialisation\n");
        return 1;
    }
    
    // Charger une playlist par défaut
    if (argc > 1) {
        // Charger le fichier ou le dossier passé en argument
        if (strstr(argv[1], ".m3u") || strstr(argv[1], ".pls")) {
            playlist_load(global_ui->playlist, argv[1]);
        } else {
            playlist_add(global_ui->playlist, argv[1]);
        }
    } else {
        // Ajouter un fichier de démonstration
        // playlist_add(global_ui->playlist, "demo.mp3");
    }
    
    // Lancer l'interface
    ui_run(global_ui);
    
    // Nettoyer
    ui_free(global_ui);
    global_ui = NULL;
    
    return 0;
}