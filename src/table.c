#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "../include/table.h"

t_table* nouvelle_table(unsigned int id, unsigned int capacite_maximale) {
    if(capacite_maximale == 0) {
        fprintf(stderr, "Table non valide. Veuillez entrer une capacité supérieure à zero.");
        exit(EXIT_FAILURE);
    }
    t_table* res = malloc(sizeof(t_table));
    res->id = id;
    res->capacite_maximale = capacite_maximale;
    res->clients = malloc(sizeof(int) * capacite_maximale);
    res->nb_clients = 0;
    res->etat = LIBRE;
    res->les_commandes_en_cours = malloc(sizeof(t_commande*) * capacite_maximale);
    for(unsigned int i = 0 ; i < capacite_maximale ; i++) {
        (res->les_commandes_en_cours)[i] = NULL;
    }
    return res;
}

