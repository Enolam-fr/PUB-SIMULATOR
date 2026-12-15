#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#include "../include/client.h"
#include "../include/log.h"
#include "../include/utils.h"


void* ecouter_sans_interruption(void* arg) {
    t_client* le_client = (t_client*)arg;

    char buf_recu[256];

    int nb_lus;

    
    while(1) {
        nb_lus = read(le_client->socket, buf_recu, 255);
        if(nb_lus <= 0) {
            printf("Fin du thread, socket fermé.\n");

            ecrire_log("logs/client.log", getpid(), "Connexion fermée, fin du thread de réception.", "");
            pthread_exit(NULL);

        }
        buf_recu[nb_lus] = '\0';

        ecrire_log("logs/client.log", getpid(), "Reçu du pub :", buf_recu);
        
        if(commence_par(buf_recu, "MESSAGE:")) {
            recevoir_message(buf_recu + 8);
        }
        else if(commence_par(buf_recu, "LIVRAISON:")) {
            recevoir_commande(buf_recu + 10);
        }
        else if(commence_par(buf_recu, "TABLES_LIBRES:")) {
            recevoir_tables_libres(buf_recu + 14);
        }
        else if(commence_par(buf_recu, "BOISSONS:")) {
            recevoir_boissons_disponibles(buf_recu + 9);   
        }
        else if(commence_par(buf_recu, "REPONSE_SERVEUR:")) {
            recevoir_reponse_appel_serveur(buf_recu + 16);
        }
        else if(commence_par(buf_recu, "REPONSE_COMMANDE:")) {
            recevoir_reponse_commande(buf_recu + 17);  
        }
        else if(commence_par(buf_recu, "INSTALLATION:")) {
            recevoir_reponse_installation(buf_recu + 13);
        }
        else if(commence_par(buf_recu, "DEMANDE_INSTALLATION:")) {
            recevoir_demande_installation(buf_recu + 21);
        }
        else if(commence_par(buf_recu, "VOTE:")) {
            recevoir_reponse_vote(buf_recu + 5);
        }
        else if(commence_par(buf_recu, "QUITTER_TABLE:")) {
            recevoir_reponse_quitter_table(buf_recu + 14);
        }
        else if(commence_par(buf_recu, "PASSAGE_SERVEUR")) {
            printf("Le serveur passe à votre table : désirez-vous consommer autre chose ?\n");
            printf("Oui : $commander <boisson>. Non : $partir pour libérer la table.\n");
            ecrire_log("logs/client.log", getpid(), "Le serveur demande si on reprend quelque chose.", "");
        }
        else if(commence_par(buf_recu, "RENVOYE")) {
            printf("Vous avez été renvoyé du pub car vous ne consommiez pas.\n");
            ecrire_log("logs/client.log", getpid(), "Renvoyé du pub.", "");
            close(le_client->socket);
            exit(EXIT_SUCCESS);
        }
        else {
            printf("Message du Pub : %s\n", buf_recu);
        }
    }
}

void terminer_progamme(t_client* le_client, pthread_t* th_recoit, char* saisie) {
    printf("Bye bye !\n");
    quitter_pub(le_client);
    pthread_join(*th_recoit, (void**)NULL);
    detruire_client(&le_client);
    free(th_recoit);
    free(saisie);
}

void lancer_nouveau_client() {
    // Initialisation des variables
    t_client* client = nouveau_client();

    // Initiation de la connexion
    initier_connexion(client);
    ecrire_log("logs/client.log", getpid(), "Client connecté au pub.", "");

    // Thread : gestion des receptions de message
    pthread_t* th_recoit = malloc(sizeof(pthread_t));
    pthread_create(th_recoit, NULL, ecouter_sans_interruption, (void*)client);

    
    printf("Commandes :\n");
    printf("Envoyer le 1er message pour discuter.\n");
    printf("$tables : pour consulter les tables libres.\n");
    printf("$installer <table choisie> : pour s'installer.\n");
    printf("$boissons : pour consulter les boissons disponibles.\n");
    printf("$commander <boisson choisie> : pour commander une boisson.\n");
    printf("$appeler : pour appeler un serveur à la table afin que celui-ci prenne les commandes.\n");
    printf("$partir : pour quitter sa table sans quitter le pub.\n");
    printf("$oui / $non : pour accepter ou refuser un client qui veut s'asseoir à votre table.\n");
    printf("$quitter : pour quitter le programme.\n");

    // Boucle principale
    char* saisie = malloc(sizeof(char) * 256);
    while(1) {
        fgets(saisie, 255, stdin);

        if(saisie[strlen(saisie) - 1] == '\n') {
            saisie[strlen(saisie) - 1] = '\0';
        }

        ecrire_log("logs/client.log", getpid(), "Saisie :", saisie);

    
        if(commence_par(saisie, "$tables")) {
            demander_tables_libres(client);
        }
        else if(commence_par(saisie, "$installer ") && strlen(saisie) > 11) {
            s_installer(client, saisie + 11);
        }
        else if(commence_par(saisie, "$boissons")) {
            demander_boissons_disponibles(client);
        }
        else if(commence_par(saisie, "$commander ") && strlen(saisie) > 11) {
            passer_commande(client, saisie + 11);
        }
        else if(commence_par(saisie, "$appeler")) {
            appeler_serveur(client);
        }
        else if(commence_par(saisie, "$oui")) {
            voter(client, 1);
        }
        else if(commence_par(saisie, "$non")) {
            voter(client, 0);
        }
        else if(commence_par(saisie, "$partir")) {
            quitter_table(client);
        }
        else if(commence_par(saisie, "$quitter")) {
            ecrire_log("logs/client.log", getpid(), "Le client quitte le pub.", "");
            terminer_progamme(client, th_recoit, saisie);
            return;
        }
        else {
            discuter(client, saisie);
        }
    }
}
