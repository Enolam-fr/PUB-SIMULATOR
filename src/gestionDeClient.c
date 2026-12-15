#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#include "../include/client.h"
#include "../include/log.h"

void* ecouter_sans_interruption(void* le_client_sans_type) {
    t_client* le_client = (t_client*)le_client_sans_type;

    char buff_reception_messages[256];

    int nb_lus;

    
    while(1) {
        nb_lus = read(le_client->socket, buff_reception_messages, 255);
        if(nb_lus <= 0) {
            printf("Fin du thread, socket fermé.\n");
            ecrire_log("logs/client.log", getpid(), "Connexion fermée, fin du thread de réception.", "");
            pthread_exit(NULL);
        }
        buff_reception_messages[nb_lus] = '\0';
        ecrire_log("logs/client.log", getpid(), "Reçu du pub :", buff_reception_messages);
        if(nb_lus >= 8 && strncmp(buff_reception_messages, "MESSAGE:", 8) == 0) {
            recevoir_message(buff_reception_messages + 8);
        }
        else if(nb_lus >= 10 && strncmp(buff_reception_messages, "LIVRAISON:", 10) == 0) {
            recevoir_commande(buff_reception_messages + 10);
        }
        else if(nb_lus >= 14 && strncmp(buff_reception_messages, "TABLES_LIBRES:", 14) == 0) {
            recevoir_tables_libres(buff_reception_messages + 14);
        }
        else if(nb_lus >= 9 && strncmp(buff_reception_messages, "BOISSONS:", 9) == 0) {
            recevoir_boissons_disponibles(buff_reception_messages + 9);   
        }
        else if(nb_lus >= 16 && strncmp(buff_reception_messages, "REPONSE_SERVEUR:", 16) == 0) {
            recevoir_reponse_appel_serveur(buff_reception_messages + 16);
        }
        else if(nb_lus >= 17 && strncmp(buff_reception_messages, "REPONSE_COMMANDE:", 17) == 0) {
            recevoir_reponse_commande(buff_reception_messages + 17);  
        }
        else if(nb_lus >= 13 && strncmp(buff_reception_messages, "INSTALLATION:", 13) == 0) {
            recevoir_reponse_installation(buff_reception_messages + 13);
        }
        else {
            printf("Message du Pub : %s\n", buff_reception_messages);
        }
    }
}

void terminer_progamme(t_client* le_client, pthread_t* thread_reception, char* buff_sortant) {
    printf("Bye bye !\n");
    quitter_pub(le_client);
    pthread_join(*thread_reception, (void**)NULL);
    detruire_client(&le_client);
    free(thread_reception);
    free(buff_sortant);
}

void lancer_nouveau_client() {
    // Initialisation des variables
    t_client* protagoniste = nouveau_client();

    // Initiation de la connexion
    initier_connexion(protagoniste);
    ecrire_log("logs/client.log", getpid(), "Client connecté au pub.", "");

    // Thread : gestion des receptions de message
    pthread_t* thread_reception = malloc(sizeof(pthread_t));
    pthread_create(thread_reception, NULL, ecouter_sans_interruption, (void*)protagoniste);

    // Affichage des commandes
    printf("Commandes :\n");
    printf("Ecrivez n'importe quoi pour discuter.\n");
    printf("$tl pour consulter les tables libres.\n");
    printf("$i <table choisie> pour s'installer.\n");
    printf("$bd pour consulter les boissons disponibles.\n");
    printf("$c <boisson choisie> pour commander une boisson.\n");
    printf("$a pour appeler un serveur à la table afin que celui-ci prenne les commandes.\n");
    printf("$q pour quitter le programme.\n");

    // Boucle principale
    char* buff_sortant = malloc(sizeof(char) * 256);
    while(1) {
        fgets(buff_sortant, 255, stdin);

        // Supression du \n résidu quand l'utilisateur a écrit son texte
        if(buff_sortant[strlen(buff_sortant) - 1] == '\n') {
            buff_sortant[strlen(buff_sortant) - 1] = '\0';
        }

        ecrire_log("logs/client.log", getpid(), "Saisie :", buff_sortant);

        // Interpretation du texte écrit par l'utilisateur
        if(strncmp(buff_sortant, "$tl", 3) == 0) {
            demander_tables_libres(protagoniste);
        }
        else if(strlen(buff_sortant) >= 4 && strncmp(buff_sortant, "$i", 2) == 0) {
            s_installer(protagoniste, buff_sortant + 3);
        }
        else if(strncmp(buff_sortant, "$bd", 3) == 0) {
            demander_boissons_disponibles(protagoniste);
        }
        else if(strlen(buff_sortant) >= 4 && strncmp(buff_sortant, "$c", 2) == 0) {
            passer_commande(protagoniste, buff_sortant + 3);
        }
        else if(strncmp(buff_sortant, "$a", 2) == 0) {
            appeler_serveur(protagoniste);
        }
        else if(strncmp(buff_sortant, "$q", 2) == 0) {
            ecrire_log("logs/client.log", getpid(), "Le client quitte le pub.", "");
            terminer_progamme(protagoniste, thread_reception, buff_sortant);
            return;
        }
        else {
            discuter(protagoniste, buff_sortant);
        }
    }
}
