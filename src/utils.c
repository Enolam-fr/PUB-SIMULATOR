#include <stdio.h>
#include <stdlib.h>

#include "../include/utils.h"

char** decouper_msg_serveur(char* msg_serveur, int nb_lus, char separateur){
    char** res = malloc(sizeof(char*) * 11); // max 10 tables libres
    int res_count = 0;
    char* current_ptr = malloc(sizeof(char) * 21); // 20 caracteres max par nom de table
    int current_ptr_count = 0;
    int i = 0;
    for( ; i < nb_lus ; i++) {
        if(msg_serveur[i] == separateur) {
            current_ptr[current_ptr_count] = '\0';
            res[res_count++] = current_ptr;
            if(res_count >= 10) {
                fprintf(stderr, "Erreur : plus de dix éléments disponibles.\n");
                exit(EXIT_FAILURE);
            }
            current_ptr = malloc(sizeof(char) * 21); // 20 caracteres max par nom de table
            current_ptr_count = 0;
        } else {
            current_ptr[current_ptr_count++] = msg_serveur[i];
            if(current_ptr_count >= 20) {
                fprintf(stderr, "Erreur : plus de 20 caractères reçus pour un seul éléments.\n");
                exit(EXIT_FAILURE);
            }
        }
    }
    current_ptr[current_ptr_count] = '\0';
    res[res_count++] = current_ptr;
    res[res_count] = NULL;
    return res;
}