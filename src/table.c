#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "../include/commande.h"
#include "../include/table.h"

t_table* nouvelle_table(unsigned int id, char*nom, unsigned int capacite_maximale) {
    if(capacite_maximale == 0) {
        fprintf(stderr, "Table non valide. Veuillez entrer une capacité supérieure à zero.");
        exit(EXIT_FAILURE);
    }
    t_table* res = malloc(sizeof(t_table));
    res->id = id;
    res->nom = malloc(strlen(nom) + 1);
    strcpy(res->nom, nom);
    res->capacite_maximale = capacite_maximale;
    res->clients = malloc(sizeof(int) * capacite_maximale);
    res->nb_clients = 0;
    res->etat = LIBRE;
    res->les_commandes_en_cours = malloc(sizeof(t_commande*) * capacite_maximale);
    for(unsigned int i = 0 ; i < capacite_maximale ; i++) {
        (res->les_commandes_en_cours)[i] = NULL;
    }
    res->nb_commandes = 0;
    return res;
}

int recevoir_client_table(t_table* la_table, int socket_client) {
    if(la_table->etat == COMPLETE) {
        fprintf(stderr, "Impossible de recevoir un client, la table est complète.\n");
        return 1;
    }
    la_table->clients[(la_table->nb_clients)++] = socket_client;
    la_table->etat = OCCUPEE;
    if(la_table->nb_clients == la_table->capacite_maximale) {
        la_table->etat = COMPLETE;
    }
    return 0;
}

int liberer_client_table(t_table* la_table, int socket_a_liberer) {
    for(unsigned int i = 0 ; i < la_table->nb_clients ; i++) {
        if(la_table->clients[i] == socket_a_liberer) {
            la_table->clients[i] = la_table->clients[la_table->nb_clients -1];
            la_table->nb_clients--;
            la_table->etat = OCCUPEE;
            if(la_table->nb_clients == 0) {
                la_table->etat = LIBRE;
            }

            // Destruction de toutes les commandes du client libéré
            for(int j = 0 ; j < la_table->nb_commandes ; j++) {
                if(la_table->les_commandes_en_cours[j] != NULL && la_table->les_commandes_en_cours[j]->le_client == socket_a_liberer) {
                    liberer_commande(la_table->les_commandes_en_cours + j);
                    la_table->les_commandes_en_cours[j] = la_table->les_commandes_en_cours[la_table->nb_commandes - 1];
                    la_table->les_commandes_en_cours[la_table->nb_commandes - 1] = NULL;
                    j--;
                    la_table->nb_commandes--;
                }
            }
            return 0;
        }
    }
    fprintf(stderr, "Pas de client correspondant à cette table dans la fonction liberer_client");
    return 1;
}

void appeler_serveur_table(t_table* la_table) {
    /**
     * Méthode pas encore écrite psq t_serveur pas encoe implémenté mais on aura qqch du style :
     * for(int i = 0 ; i < nb_serveurs ; i++) {
     *     if(est_libre(les_serveurs[i])) {
     *         prendre_commandes(les_serveurs[i], la_table);
     *         for(int i = 0 ; i < la_table->nb_commandes ; i++) {
     *             liberer_commande(la_table->commandes + i);
     *         }
     *         la_table->nb_commandes = 0;
     *     }
     * }
     */
    la_table = la_table; // Juste pour pas avoir de warnings
}

void recevoir_livraison_table(t_table* la_table, t_commande** la_livraison) {
    for(int i = 0 ; la_livraison[i] != NULL ; i++) {
        for(unsigned int j = 0 ; j < la_table->nb_clients ; j++) {
            if(la_table->clients[j] == la_livraison[i]->le_client) {
                char* buff_ecriture = malloc(sizeof(char) * 256);
                strcpy(buff_ecriture, "LIVRAISON:");
                strcat(buff_ecriture, la_livraison[i]->le_produit->nom);
                write(la_table->clients[j], buff_ecriture, 11 + strlen(la_livraison[i]->le_produit->nom));
                free(buff_ecriture);
            }
        }
    }
}

void liberer_table(t_table* la_table) {
    if(la_table == NULL) {
        fprintf(stderr, "Impossible de libérer un pointeur NULL (liberer table).\n");
        return;
    }
    for(int i = 0 ; i < la_table->nb_commandes ; i++) {
        liberer_commande(la_table->les_commandes_en_cours + i);
    }
    free(la_table->les_commandes_en_cours);
    free(la_table->clients);
    free(la_table->nom);
    free(la_table);
}


