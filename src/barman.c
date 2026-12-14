#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include "../include/barman.h"



t_barman* nouveau_barman(void) {
    t_barman* barman = malloc(sizeof(t_barman));
    if (barman == NULL) {
        return NULL;
    }
    barman->commandes_en_attente = NULL;
    barman->nb_commandes = 0;
    barman->stock = NULL;
    barman->nb_produits = 0;
    barman->actif = 1;
    if (pthread_mutex_init(&barman->mutex, NULL) != 0) {
        free(barman);
        return NULL;
    }
    if (pthread_create(&barman->thread, NULL, travailler_barman, barman) != 0) {
        pthread_mutex_destroy(&barman->mutex);
        free(barman);
        return NULL;
    }
    return barman;
}

void fermer_barman(t_barman* barman) {
    if (barman == NULL) {
        return;
    }
    pthread_mutex_lock(&barman->mutex);
    barman->actif = 0;
    pthread_mutex_unlock(&barman->mutex);
    pthread_join(barman->thread, NULL);
    free(barman->commandes_en_attente);
    free(barman->stock);
    pthread_mutex_destroy(&barman->mutex);
    free(barman);
}

void* travailler_barman(void* arg){
    return arg;
}