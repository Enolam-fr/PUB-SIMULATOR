#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>
#include "../include/barman.h"
#include "../include/log.h"
#include "../include/pub.h"
#include "../include/client.h"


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


int ajouter_commande_barman(t_barman* barman,t_commande* commande,struct s_serveur* serveur) {
    t_commande_barman* element = malloc(sizeof(t_commande_barman));
    if (element == NULL) {
        return 1;
    }
    element->commande = commande;
    element->serveur = serveur;
    pthread_mutex_lock(&barman->mutex);
    t_commande_barman** nouvelle_file = malloc((barman->nb_commandes + 1) * sizeof(t_commande_barman*));
    if (nouvelle_file == NULL) {
        pthread_mutex_unlock(&barman->mutex);
        free(element);
        return 1;
    }

    for (int i = 0; i < barman->nb_commandes; i++) { // On recréer toute l'ancienne file.
        nouvelle_file[i] = barman->commandes_en_attente[i];
    }
    nouvelle_file[barman->nb_commandes] = element;
    free(barman->commandes_en_attente);
    barman->commandes_en_attente = nouvelle_file;
    barman->nb_commandes++;
    pthread_mutex_unlock(&barman->mutex);
    return 0;
}

void* travailler_barman(void* arg){
    t_barman* mon_barman = (t_barman*) arg;
    ecrire_log("logs/barman.log", 0, "Le barman prend son service.", "");
    while(1){
        t_commande_barman* ma_commande = NULL;
        pthread_mutex_lock(&mon_barman->mutex);
        if(!mon_barman->actif){
            pthread_mutex_unlock(&mon_barman->mutex);
            break;
        }
        if(mon_barman->nb_commandes > 0){
            ma_commande = mon_barman->commandes_en_attente[0];
           for (int i = 1; i < mon_barman->nb_commandes; i++) {
                mon_barman->commandes_en_attente[i - 1] = mon_barman->commandes_en_attente[i];
            }
            mon_barman->nb_commandes--;
        }
        pthread_mutex_unlock(&mon_barman->mutex);
        if(ma_commande == NULL){
            sleep(1);
            continue;
        }
        t_commande* commande = ma_commande->commande;
        t_produit* produit = commande->le_produit;

        pthread_mutex_lock(&mon_barman->mutex);

        if (produit->quantite > 0) {
            produit->quantite--;
            commande->en_rupture = 0;
        } else {
            commande->en_rupture = 1;
        }
        pthread_mutex_unlock(&mon_barman->mutex);
         if (commande->en_rupture) {
            printf("Produit en rupture de stock !\n");
            ecrire_log("logs/barman.log",commande->le_client,"Produit en rupture :",produit->nom);
        } else {
            printf("Commande en préparation !\n");
            ecrire_log("logs/barman.log",commande->le_client,"Préparation de",produit->nom);
            sleep(produit->temps_prepa);
            printf("La commande est prête !\n");
            ecrire_log("logs/barman.log",commande->le_client,"Commande prête :",produit->nom);
        }

        pthread_mutex_lock(&mon_barman->mutex);
        ma_commande->serveur->nb_pretes++;
        pthread_cond_signal(&ma_commande->serveur->condition_pretes);
        pthread_mutex_unlock(&mon_barman->mutex);
        free(ma_commande);
    }
    ecrire_log("logs/barman.log", 0, "Le barman termine son service.", "");
    return NULL;
}