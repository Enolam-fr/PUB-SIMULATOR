#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>



#include "../include/pub.h"
#include "../include/serveur.h"
#include "../include/log.h"



t_serveur* serveur_nouveau(unsigned int id, struct s_pub* le_pub) {
    t_serveur* res = malloc(sizeof(t_serveur));
    if (res == NULL) {
        fprintf(stderr, "Erreur malloc (serveur_nouveau)\n");
        return NULL;
    }
    res->id = id;
    res->etat = DISPONIBLE; // On suppose qu'une table est libre en état defaults
    res->la_table = NULL;
    res->les_commandes = NULL;
    res->nb_commandes = 0;
    res->le_pub = le_pub;
    res->nb_pretes = 0;
    res->delai_deplacement_serveur = DELAI_DEPLACEMENT_DEFAUT;
    pthread_cond_init(&res->condition_pretes, NULL);
    return res;
}


void serveur_appeler(struct s_pub* le_pub, t_table* la_table) {

    if(la_table->serveur_appele) {
        return; // un serveur est déjà appelé ou en route pour cette table
    }

    for(unsigned int i = 0 ; i < le_pub->nb_appels ; i++) {
        if(le_pub->file_appels[i] == la_table) {
            return; // on ne prend pas deux fois la même table
        }
    }

    if (le_pub->nb_appels >= le_pub->nb_tables) {
        fprintf(stderr, "File d'appels pleine (serveur_appeler)\n");
        ecrire_log("logs/pub.log", la_table->id, "File d'appels pleine, appel ignoré :", la_table->nom);
        return;
    }

    le_pub->file_appels[le_pub->nb_appels] = la_table;
    la_table->serveur_appele = 1;
    if(la_table->etape == PRISE_DE_COMMANDE) {
        changer_etape_table(la_table, RECEPTION_SERVEUR);
    }
    
    le_pub->nb_appels++;
    ecrire_log("logs/pub.log", la_table->id, "Appel d'un serveur par", la_table->nom);
    pthread_cond_signal(&le_pub->condition_appels);
}


void serveur_liberer(t_serveur* le_serveur) {
    if(le_serveur == NULL) {
        return;
    }

    if(le_serveur->les_commandes != NULL) {
        for(int i = 0 ; i < le_serveur->nb_commandes ; i++) {

            liberer_commande(le_serveur->les_commandes + i);

        }
        free(le_serveur->les_commandes);
    }
    pthread_cond_destroy(&le_serveur->condition_pretes);
    free(le_serveur);
}



void serveur_passer_table(t_serveur* le_serveur, t_table* la_table) {
    for (unsigned int j = 0; j < la_table->nb_clients; j++) {
        if (!la_table->passage_fait[j] && time(NULL) - la_table->derniere_commande[j] > DELAI_PASSAGE_SERVEUR) {
            // MSG_NOSIGNAL : pas de plantage du pub si le client est déjà parti
            send(la_table->clients[j], "PASSAGE_SERVEUR", 16, MSG_NOSIGNAL);
            la_table->passage_fait[j] = 1; // une seule question par période sans commande
            ecrire_log("logs/serveurs.log", le_serveur->id, "Demande si le client reprend quelque chose à la", la_table->nom);
        }
    }
    la_table->passage_demande = 0;
}

void* serveur_travailler(void* le_serveur) {
    t_serveur* serveur = (t_serveur*) le_serveur;
    struct s_pub* le_pub = serveur->le_pub;
      while (1) { //On laisse 1 pour le moment , idk si on va faire un systeme de fermeture ou pas

        pthread_mutex_lock(&le_pub->mutex);

        while (le_pub->nb_appels == 0) {
            pthread_cond_wait(&le_pub->condition_appels, &le_pub->mutex); // en attente qu'une table appelle le serveur
        }

        t_table* la_table = le_pub->file_appels[0];

        for (unsigned int i = 0; i < le_pub->nb_appels - 1; i++) {

            le_pub->file_appels[i] = le_pub->file_appels[i+1];

        }

        le_pub->nb_appels--;
        ecrire_log("logs/serveurs.log", serveur->id, "Va à la", la_table->nom);

        // Déplacement jusqu'à la table : on rend le mutex pour ne pas bloquer le pub pendant le trajet
        pthread_mutex_unlock(&le_pub->mutex);
        sleep(serveur->delai_deplacement_serveur);
        pthread_mutex_lock(&le_pub->mutex);
        ecrire_log("logs/serveurs.log", serveur->id, "Arrivé à la", la_table->nom);

        if (la_table->passage_demande) {
            serveur_passer_table(serveur, la_table);
        }

        if (serveur_prendre_commandes(serveur, la_table) == 0) {
            ecrire_log("logs/serveurs.log", serveur->id, "Commandes prises à la", la_table->nom);

            serveur_transmettre_commandes(serveur);
            ecrire_log("logs/serveurs.log", serveur->id, "Commandes transmises au barman.", "");


            pthread_mutex_unlock(&le_pub->mutex);   
            serveur_attendre_commandes(serveur);
            pthread_mutex_lock(&le_pub->mutex);    

            serveur_livrer_commandes(serveur);
            ecrire_log("logs/serveurs.log", serveur->id, "Commandes livrées à la", la_table->nom);
        }
        else {
            la_table->serveur_appele = 0; // rien n'est pris : la table pourra rappeler un serveur
            if(la_table->etape == RECEPTION_SERVEUR) {
                changer_etape_table(la_table, PRISE_DE_COMMANDE);
            }
            ecrire_log("logs/serveurs.log", serveur->id, "Commandes incomplètes, rien n'est pris à la", la_table->nom);
        }

        pthread_mutex_unlock(&le_pub->mutex);
    }



    return NULL;
}

void serveur_livrer_commandes(t_serveur* le_serveur) {
    le_serveur->etat = LIVRAISON;

    if(le_serveur->la_table != NULL && le_serveur->les_commandes != NULL) {
        changer_etape_table(le_serveur->la_table, LIVRAISON_TABLE);
        recevoir_livraison_table(le_serveur->la_table, le_serveur->les_commandes);
        // Si la table a déjà rappelé un serveur pendant la préparation, on attend ce serveur
        if(le_serveur->la_table->serveur_appele) {
            changer_etape_table(le_serveur->la_table, RECEPTION_SERVEUR);
        } else {
            changer_etape_table(le_serveur->la_table, PRISE_DE_COMMANDE);
        }
    }

    
    for(int i = 0 ; i < le_serveur->nb_commandes ; i++) {
        liberer_commande(le_serveur->les_commandes + i);
    }

    free(le_serveur->les_commandes);

    le_serveur->les_commandes = NULL;
    le_serveur->nb_commandes = 0;
    le_serveur->la_table = NULL;
    le_serveur->etat = DISPONIBLE;
}

void serveur_transmettre_commandes(t_serveur* le_serveur) {

    le_serveur->etat = TRANSMISSION;

     for(int i = 0 ; i < le_serveur->nb_commandes ; i++) {

    ajouter_commande_barman(le_serveur->le_pub->le_barman, le_serveur->les_commandes[i], le_serveur);
    
    }

}

int serveur_prendre_commandes(t_serveur* le_serveur, t_table* la_table){
  

    if( (int) la_table->nb_clients != la_table->nb_commandes){

            return 1;
        }
    
    // +1 : le tableau finit par NULL (recevoir_livraison_table s'arrête dessus)
    le_serveur->les_commandes = malloc((la_table->nb_commandes + 1) * sizeof(t_commande*));


    if (le_serveur->les_commandes == NULL) {
        return 1;
    }


    for (int i = 0; i < la_table->nb_commandes; i++) {

        le_serveur->les_commandes[i] = la_table->les_commandes_en_cours[i];
        la_table->les_commandes_en_cours[i] = NULL; // le serveur devient propriétaire : pas de double free

    }
    le_serveur->les_commandes[la_table->nb_commandes] = NULL;

    le_serveur->nb_commandes = la_table->nb_commandes;
    le_serveur->nb_pretes = 0;
    le_serveur->la_table = la_table;
    la_table->nb_commandes = 0;
    la_table->serveur_appele = 0; // la table pourra rappeler un serveur
    changer_etape_table(la_table, COMMANDES_EN_COURS);

    le_serveur->etat = COMMANDE_PRISE;

    return 0;

    }


void serveur_attendre_commandes(t_serveur* le_serveur){
    t_barman* barman = le_serveur->le_pub->le_barman;
    pthread_mutex_lock(&barman->mutex);
    while (le_serveur->nb_pretes < le_serveur->nb_commandes) {
        pthread_cond_wait(&le_serveur->condition_pretes, &barman->mutex);
    }
    pthread_mutex_unlock(&barman->mutex);
}



