#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "client.h"
#include "utils.h"

#define SEPARATEUR ';'

t_client* nouveau_client() {
    t_client* res = malloc(sizeof(t_client));
    res->socket = -1;
    res->adresse_ip_pub = malloc(sizeof(struct sockaddr_in));
    memset(res->adresse_ip_pub, 0, sizeof(*(res->adresse_ip_pub)));
    return res;
}

void initier_connexion(t_client* le_client) {
    // Déclaration des variables
    char buff_addr_ip[21];
    memset(buff_addr_ip, 0, 21 * sizeof(char));
    unsigned int buff_port = 0;

    // Demande d'informations
    printf("Entrez l'adresse IPV4 du pub (max 20 caractères) : ");
    scanf("%s", buff_addr_ip);
    printf("\n");
    printf("Entrez le port du pub : ");
    scanf("%u", &buff_port);
    printf("\n");

    // Modification de le_client
    le_client->socket = socket(PF_INET, SOCK_STREAM, 0);
    if(le_client->socket == -1) {
        fprintf(stderr, "La création d'un socket a échoué pour le client.\n");
        exit(EXIT_FAILURE);
    }
    le_client->adresse_ip_pub->sin_family = AF_INET;
    le_client->adresse_ip_pub->sin_port = htons(buff_port);
    le_client->adresse_ip_pub->sin_addr.s_addr = inet_addr(buff_addr_ip);

    // Connexion au pub
    if(connect(le_client->socket, (struct sockaddr*)(le_client->adresse_ip_pub), sizeof(struct sockaddr_in)) != 0) {
        close(le_client->socket);
        fprintf(stderr, "La connextion au pub a échoué pour le client.\n");
        exit(EXIT_FAILURE);
    }
    printf("Connecté au pub.\n");
}

void quitter_pub(t_client* le_client) {
    close(le_client->socket);
    le_client->socket = -1;
    printf("Déconnecté du pub.\n");
}

void detruire_client(t_client** le_client) {
    t_client* obj_a_detruire = *le_client;
    close(obj_a_detruire->socket);
    obj_a_detruire->socket = -1;
    free(obj_a_detruire->adresse_ip_pub);
    free(obj_a_detruire);
    *le_client = NULL;
}

char** demander_tables_libres(t_client* le_client) {
    // Envoi de la requête au pub
    char buff_socket[256];
    int nb_lus;
    write(le_client->socket, "REQUEST_TABLES_LIBRES", 22);

    // Récupération de la réponse brute du pub dans un buffer
    nb_lus = read(le_client->socket, buff_socket, 256);
    if(nb_lus <= 0) {
        fprintf(stderr, "Erreur de socket (read) dans demander_tables_libres.\n");
        exit(EXIT_FAILURE);
    }
    printf("Demande de table disponible.");

    // Transformation de la réponse brute du serveur en quelque chose qu'on sait lire et utiliser.
    return decouper_msg_serveur(buff_socket, nb_lus, SEPARATEUR);
}

void s_installer(t_client* le_client, char* table_choisie) {
    // Verification de table_choisie
    if(table_choisie == NULL) {
        fprintf(stderr, "Impossible de s'installer : veuillez renseigner une table valide.\n");
        return;
    }

    // Initialisation des variables
    char buff_socket[256];
    int nb_lus;
    char* msg_installation = malloc(22 + strlen(table_choisie));
    strcpy(msg_installation, "REQUEST_INSTALLATION:");
    strcat(msg_installation, table_choisie);

    // Envoi d'un message d'installation au pub
    write(le_client->socket, msg_installation, strlen(msg_installation));
    printf("En attente d'installation...\n");

    // Récupération de la réponse et confirmation
    nb_lus = read(le_client->socket, buff_socket, 256);
    if(nb_lus <= 0) {
        fprintf(stderr, "Erreur de socket (read) dans s_installer.\n");
        exit(EXIT_FAILURE);
    }
    if(strncmp(buff_socket, "OK", 2) == 0) {
        printf("Installé à la table %s\n", table_choisie);
    } else {
        fprintf(stderr, "Impossible de s'installer à la table choisie. Veuillez choisir une autre table.\n");
    }

    // Libération des ressources
    free(msg_installation);
}

char** demander_boissons_disponibles(t_client* le_client) {
    // Envoi de la requête au pub
    char buff_socket[256];
    int nb_lus;
    write(le_client->socket, "REQUEST_BOISSONS_DISPO", 23);

    // Récupération de la réponse brute du pub dans un buffer
    nb_lus = read(le_client->socket, buff_socket, 256);
    if(nb_lus <= 0) {
        fprintf(stderr, "Erreur de socket (read) dans demander_boissons_disponibles.\n");
        exit(EXIT_FAILURE);
    }
    printf("Demande de boisson disponible.");

    // Transformation de la réponse brute du serveur en quelque chose qu'on sait lire et utiliser.
    return decouper_msg_serveur(buff_socket, nb_lus, SEPARATEUR);
}

void passer_commande(t_client* le_client, char* boisson_choisie) {
    // Verification de boisson_choisie
    if(boisson_choisie == NULL) {
        fprintf(stderr, "Impossible de passer commande : veuillez renseigner une boisson valide.\n");
        return;
    }

    // Initialisation des variables
    char buff_socket[256];
    int nb_lus;
    char* msg_commande = malloc(18 + strlen(boisson_choisie));
    strcpy(msg_commande, "REQUEST_COMMANDE:");
    strcat(msg_commande, boisson_choisie);

    // Envoi d'un message d'installation au pub
    write(le_client->socket, msg_commande, strlen(msg_commande));

    // Récupération de la réponse et confirmation
    nb_lus = read(le_client->socket, buff_socket, 256);
    if(nb_lus <= 0) {
        fprintf(stderr, "Erreur de socket (read) dans passer_commande.\n");
        exit(EXIT_FAILURE);
    }
    if(strncmp(buff_socket, "OK", 2) == 0) {
        printf("Commande %s déposée. Elle reste sur la table en attendant qu'un serveur arrive.\n", boisson_choisie);
    } else {
        fprintf(stderr, "Impossible de commander la boisson choisie. Veuillez commander une autre boisson.\n");
    }

    // Libération des ressources
    free(msg_commande);
}

void appeler_serveur(t_client* le_client) {
    // Envoi de la requête au pub
    char buff_socket[256];
    int nb_lus;
    write(le_client->socket, "REQUEST_SERVEUR", 16);

    // Récupération de la réponse
    nb_lus = read(le_client->socket, buff_socket, 256);
    if(nb_lus <= 0) {
        fprintf(stderr, "Erreur de socket (read) dans appeler_serveur.\n");
        exit(EXIT_FAILURE);
    }
    if(strncmp(buff_socket, "OK", 2) == 0) {
        printf("Le serveur est passé et a bien pris toutes les commandes. Celles-ci arriveront dans quelques instants.\n");
    } else if(strncmp(buff_socket, "PAS_ASSEZ_DE_COMMANDES", 22) == 0) {
        fprintf(stderr, "L'ensemble de la table n'a pas commandé, veuillez tous choisir une boisson puis rappeler un serveur.\n");
    } else if(strncmp(buff_socket, "NON_DISPONIBLE", 14) == 0) {
        fprintf(stderr, "Aucun serveur disponible actuellement. Veuillez réessayer plus tard.\n");
    } else {
        fprintf(stderr, "Impossible d'appeler un serveur. Veuillez réessayer plus tard.\n");
    }
}

void discuter(t_client* le_client, char* le_message) {
    char* msg_chat = malloc(9 + strlen(le_message));
    strcpy(msg_chat, "MESSAGE:");
    strcat(msg_chat, le_message);
    write(le_client->socket, msg_chat, strlen(msg_chat));
    free(msg_chat);
}

void recevoir_message(char* le_message) {
    printf("DISCUSSION - %s\n", le_message);
}

void recevoir_commande(char* la_commande) {
    printf("Commande %s reçue !\n", la_commande);
}


