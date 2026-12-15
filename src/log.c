#include <stdio.h>
#include <pthread.h>
#include <sys/stat.h>
#include "../include/log.h"

pthread_mutex_t mutex_log = PTHREAD_MUTEX_INITIALIZER; // un seul thread écrit à la fois

void ecrire_log(const char* nom_fichier, int id, const char* message, const char* details) {
    pthread_mutex_lock(&mutex_log);
    mkdir("logs", 0755);
    FILE* fichier = fopen(nom_fichier, "a");
    if (fichier != NULL) {
        fprintf(fichier, "%d : %s %s\n", id, message, details);
        fclose(fichier);
    }
    pthread_mutex_unlock(&mutex_log);
}
