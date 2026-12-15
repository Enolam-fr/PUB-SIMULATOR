#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "../include/commande.h"
#include "../include/table.h"
#include "../include/serveur.h"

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
    res->derniere_commande = malloc(sizeof(time_t) * capacite_maximale);
    res->passage_fait = malloc(sizeof(int) * capacite_maximale);
    res->passage_demande = 0;
    res->a_accepte = malloc(sizeof(int) * capacite_maximale);
    res->demandeur = NULL;
    res->debut_demande = 0;
    res->nb_clients = 0;
    res->etat = LIBRE;
    res->etape = PRISE_DE_COMMANDE;
    res->les_commandes_en_cours = malloc(sizeof(t_commande*) * capacite_maximale);
    res->le_pub = NULL;
    for(unsigned int i = 0 ; i < capacite_maximale ; i++) {
        (res->les_commandes_en_cours)[i] = NULL;
    }
    res->nb_commandes = 0;
    res->serveur_appele = 0;
    return res;
}

int recevoir_client_table(t_table* la_table, int socket_client) {
    if(la_table->etat == COMPLETE) {
        fprintf(stderr, "Impossible de recevoir un client, la table est complète.\n");
        return 1;
    }
    la_table->clients[la_table->nb_clients] = socket_client;
    la_table->derniere_commande[la_table->nb_clients] = time(NULL); // le compteur démarre à l'installation
    la_table->passage_fait[la_table->nb_clients] = 0;
    la_table->a_accepte[la_table->nb_clients] = 0;
    la_table->nb_clients++;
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
            la_table->derniere_commande[i] = la_table->derniere_commande[la_table->nb_clients -1];
            la_table->passage_fait[i] = la_table->passage_fait[la_table->nb_clients -1];
            la_table->a_accepte[i] = la_table->a_accepte[la_table->nb_clients -1];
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

    
int appeler_serveur_table(struct s_pub* le_pub, t_table* la_table) {
    if (la_table->nb_commandes < (int) la_table->nb_clients) {
        return 1;
    }
    serveur_appeler(le_pub, la_table);
    
    return 0;
}

void noter_commande_client(t_table* la_table, int socket_client) {
    for(unsigned int i = 0 ; i < la_table->nb_clients ; i++) {
        if(la_table->clients[i] == socket_client) {
            la_table->derniere_commande[i] = time(NULL);
            return;
        }
    }
}

int ajouter_commande(t_table* la_table, int socket_commandeur, t_produit* produit) {
    if(produit == NULL) {
        fprintf(stderr, "Produit non reconnu, impossible d'ajouter commande.\n");
        return 1;
    }

    // Vérification que le client n'a pas deja commandé
    for(int i = 0 ; i < la_table->nb_commandes ; i++) {
        if(la_table->les_commandes_en_cours[i]->le_client == socket_commandeur) {
            fprintf(stderr, "Impossible pour un client de commander deux fois.\n");
            return 1;
        }
    }

    // Garde normalement tout le temps vraie mais il vaut mieux être prudent
    if(la_table->nb_commandes < (int)la_table->nb_clients)
    {
        la_table->les_commandes_en_cours[la_table->nb_commandes] = nouvelle_commande(socket_commandeur, produit);
        la_table->nb_commandes++;
        noter_commande_client(la_table, socket_commandeur);
        return 0;
    }
    
    return 1;
}


void recevoir_livraison_table(t_table* la_table, t_commande** la_livraison) {
    for(int i = 0 ; la_livraison[i] != NULL ; i++) {
        for(unsigned int j = 0 ; j < la_table->nb_clients ; j++) {
            if(la_table->clients[j] == la_livraison[i]->le_client) {
                la_table->derniere_commande[j] = time(NULL); // compteur du videur remis à zéro à la livraison
                la_table->passage_fait[j] = 0;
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
    free(la_table->derniere_commande);
    free(la_table->passage_fait);
    free(la_table->a_accepte);
    free(la_table->clients);
    free(la_table->nom);
    free(la_table);
}

int client_est_a_table(t_table* la_table, int socket_client) {
    for(unsigned int i = 0 ; i < la_table->nb_clients ; i++) {
        if(la_table->clients[i] == socket_client) {
            return 1;
        }
    }
    return 0;
}

void noter_commande_client(t_table* la_table, int socket_client) {
    for(unsigned int i = 0 ; i < la_table->nb_clients ; i++) {
        if(la_table->clients[i] == socket_client) {
            la_table->derniere_commande[i] = time(NULL);
            la_table->passage_fait[i] = 0;
            return;
        }
    }
}

int tous_ont_accepte(t_table* la_table) {
    for(unsigned int i = 0 ; i < la_table->nb_clients ; i++) {
        if(!la_table->a_accepte[i]) {
            return 0;
        }
    }
    return 1;
}

void changer_etape_table(t_table* la_table, enum etape_table nouvelle_etape) {
    char* noms_etapes[] = {"prise de commande", "réception du serveur", "commandes en cours", "livraison"};
    la_table->etape = nouvelle_etape;
    printf("[PUB] %s : %s\n", la_table->nom, noms_etapes[nouvelle_etape]);
}
