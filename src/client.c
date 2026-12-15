#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "../include/client.h"
#include "../include/utils.h"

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
    getchar(); // Permet d'enlever le \n et corriger l'erreur d'envoie message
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

void demander_tables_libres(t_client* le_client) {
    // Envoi de la requête au pub
    write(le_client->socket, "REQUEST_TABLES_LIBRES", 22);
}

void recevoir_tables_libres(char* reponse) {
    // Transformation de la réponse brute du serveur en quelque chose qu'on sait lire et utiliser.
    char** les_tables = decouper_msg_serveur(reponse, strlen(reponse), SEPARATEUR); 
    // Affichage des tables
    printf("Tables libres : \n");
    for(char** ma_tete = les_tables ; *ma_tete != NULL ; ma_tete++)  {
        printf(" - %s\n", *ma_tete);
    }

    // Libération des ressources
    for(char** ma_tete = les_tables ; *ma_tete != NULL ; ma_tete++)  {
        free(*ma_tete);
    }
    free(les_tables);
}

void s_installer(t_client* le_client, char* table_choisie) {
    // Verification de table_choisie
    if(table_choisie == NULL) {
        fprintf(stderr, "Impossible de s'installer : veuillez renseigner une table valide.\n");
        return;
    }

    // Initialisation des variables
    char* msg_installation = malloc(22 + strlen(table_choisie));
    strcpy(msg_installation, "REQUEST_INSTALLATION:");
    strcat(msg_installation, table_choisie);

    // Envoi d'un message d'installation au pub
    write(le_client->socket, msg_installation, strlen(msg_installation));
    printf("En attente d'installation...\n");

    // Libération des ressources
    free(msg_installation);
}

void recevoir_reponse_installation(char* reponse) {
    if(commence_par(reponse, "OK")) {
        printf("Installé à la table %s\n", reponse + 3);
    } else if(commence_par(reponse, "ATTENTE")) {
        printf("Des clients sont déjà assis à cette table : ils votent pour vous accepter ou non...\n");
    } else if(commence_par(reponse, "REFUSE")) {
        printf("Un client de la table a refusé votre arrivée. Veuillez choisir une autre table.\n");
    } else if(commence_par(reponse, "OCCUPEE")) {
        fprintf(stderr, "Un autre client attend déjà une réponse à cette table. Veuillez réessayer plus tard.\n");
    } else if(commence_par(reponse, "DEJA_INSTALLE")) {
        fprintf(stderr, "Vous êtes déjà installé à une table : faites $partir avant d'en changer.\n");
    } else {
        fprintf(stderr, "Impossible de s'installer à la table choisie. Veuillez choisir une autre table.\n");
    }
}

void demander_boissons_disponibles(t_client* le_client) {
    // Envoi de la requête au pub
    write(le_client->socket, "REQUEST_BOISSONS_DISPO", 23);
}

void recevoir_boissons_disponibles(char* reponse) {
    // Transformation de la réponse brute du serveur en quelque chose qu'on sait lire et utiliser.
    char** les_boissons = decouper_msg_serveur(reponse, strlen(reponse), SEPARATEUR);

    // Affichage des boissons
    printf("Boissons disponibles : \n");
    for(char** ma_tete = les_boissons ; *ma_tete != NULL ; ma_tete++)  {
        printf(" - %s\n", *ma_tete);
    }

    // Libération des ressources
    for(char** ma_tete = les_boissons ; *ma_tete != NULL ; ma_tete++)  {
        free(*ma_tete);
    }
    free(les_boissons);
}

void passer_commande(t_client* le_client, char* boisson_choisie) {
    // Verification de boisson_choisie
    if(boisson_choisie == NULL) {
        fprintf(stderr, "Impossible de passer commande : veuillez renseigner une boisson valide.\n");
        return;
    }

    // Initialisation des variables
    char* msg_commande = malloc(18 + strlen(boisson_choisie));
    strcpy(msg_commande, "REQUEST_COMMANDE:");
    strcat(msg_commande, boisson_choisie);

    // Envoi d'un message d'installation au pub
    write(le_client->socket, msg_commande, strlen(msg_commande));

    // Libération des ressources
    free(msg_commande);
}

void recevoir_reponse_commande(char* reponse) {
    if(commence_par(reponse, "OK")) {
        printf("Commande déposée. Elle reste sur la table en attendant qu'un serveur arrive.\n");
    } else if(commence_par(reponse, "RUPTURE")) {
        printf("Désolé, ce produit est en rupture de stock. Veuillez commander une autre boisson.\n");
    } else {
        fprintf(stderr, "Impossible de commander la boisson choisie. Peut-être votre commande n'a t-elle pas encore été récupérée ?\n");
    }
}

void appeler_serveur(t_client* le_client) {
    // Envoi de la requête au pub
    write(le_client->socket, "REQUEST_SERVEUR", 16);
}

void quitter_table(t_client* le_client) {
    // Envoi de la requête au pub
    write(le_client->socket, "REQUEST_QUITTER_TABLE", 22);
}

void voter(t_client* le_client, int accepte) {
    // Envoi de la requête au pub
    if(accepte) {
        write(le_client->socket, "REQUEST_VOTE:OUI", 17);
    } else {
        write(le_client->socket, "REQUEST_VOTE:NON", 17);
    }
}

void recevoir_demande_installation(char* le_demandeur) {
    printf("Le client %s demande à s'asseoir à votre table.\n", le_demandeur);
    printf("$oui pour accepter, $non pour refuser. Sans refus, il sera accepté automatiquement.\n");
}

void recevoir_reponse_vote(char* reponse) {
    if(commence_par(reponse, "OK")) {
        printf("Vote enregistré.\n");
    } else if(commence_par(reponse, "ACCEPTE")) {
        printf("Le nouveau client a été accepté à la table.\n");
    } else if(commence_par(reponse, "REFUSE")) {
        printf("Le nouveau client a été refusé à la table.\n");
    } else if(commence_par(reponse, "ANNULE")) {
        printf("Le client qui demandait à s'asseoir a renoncé.\n");
    } else {
        fprintf(stderr, "Impossible de voter : aucune demande d'installation en cours à votre table.\n");
    }
}

void recevoir_reponse_quitter_table(char* reponse) {
    if(commence_par(reponse, "OK")) {
        printf("Vous avez quitté votre table. Vous pouvez vous installer à une autre table.\n");
    } else {
        fprintf(stderr, "Impossible de quitter la table : vous n'êtes installé à aucune table.\n");
    }
}

void recevoir_reponse_appel_serveur(char* reponse) {
    if(commence_par(reponse, "OK")) {
        printf("Le serveur est passé et a bien pris toutes les commandes. Celles-ci arriveront dans quelques instants.\n");
    } else if(commence_par(reponse, "PAS_ASSEZ_DE_COMMANDES")) {
        fprintf(stderr, "L'ensemble de la table n'a pas commandé, veuillez tous choisir une boisson puis rappeler un serveur.\n");
    } else if(commence_par(reponse, "NON_DISPONIBLE")) {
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

void detruire_client(t_client** le_client) {
    t_client* obj_a_detruire = *le_client;
    close(obj_a_detruire->socket);
    obj_a_detruire->socket = -1;
    free(obj_a_detruire->adresse_ip_pub);
    free(obj_a_detruire);
    *le_client = NULL;
}

