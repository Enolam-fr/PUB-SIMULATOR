#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>
#include "../include/pub.h"
#include "../include/log.h"
#include "../include/serveur.h"
#include "../include/utils.h"



t_pub* nouveau_pub(unsigned int port, unsigned int nb_tables){
    t_pub* mon_pub = malloc(sizeof(t_pub));
    if(mon_pub == NULL){
        fprintf(stderr,"Allocation de mémoire du pub échouée.\n");
        exit(EXIT_FAILURE);
    }

    mon_pub->socket_accueil = socket(PF_INET,SOCK_STREAM,0);

    if(mon_pub->socket_accueil == -1){
        fprintf(stderr,"Ouverture du socket pub échouée.\n");
        free(mon_pub);
        exit(EXIT_FAILURE);
    }
    int reutiliser = 1;
    setsockopt(mon_pub->socket_accueil, SOL_SOCKET, SO_REUSEADDR, &reutiliser, sizeof(reutiliser));

    mon_pub->le_barman = nouveau_barman();
    if (mon_pub->le_barman == NULL){
        fprintf(stderr,"Ajout d'un barman échoué.\n");
        free(mon_pub);
        exit(EXIT_FAILURE);
    }

    
    mon_pub->file_appels = malloc(sizeof(t_table*) * nb_tables);
    if (mon_pub->file_appels == NULL){
        fprintf(stderr,"Erreur d'allocation de la file d'appels\n"); // On evite un deuxieme appel de serveur à cause du minuteur et du delai de marche du serveur
        free(mon_pub);
        exit(EXIT_FAILURE);
    }
    mon_pub->nb_appels = 0;

    mon_pub->port = port;

    mon_pub->adresse_ip.sin_addr.s_addr = INADDR_ANY; // Il écoutera partout comme ça
    mon_pub->adresse_ip.sin_family = AF_INET;
    mon_pub->adresse_ip.sin_port = htons(port);

    mon_pub->les_tables = malloc(sizeof(t_table*) * (nb_tables + 1));
    for(unsigned int i = 0 ; i < nb_tables ; i++) {
        char nom[30];
        snprintf(nom, sizeof(nom), "TABLE%u", i);
        mon_pub->les_tables[i] = nouvelle_table(i, nom, 5);
    }
    mon_pub->les_tables[nb_tables] = NULL;
    mon_pub->nb_tables = nb_tables;

    mon_pub->les_produits = creer_carte(&mon_pub->nb_produits);
    if (mon_pub->les_produits == NULL) {
        free(mon_pub);
        exit(EXIT_FAILURE);
    }

    if (pthread_mutex_init(&mon_pub->mutex,NULL) != 0){
        fprintf(stderr,"Erreur d'initialisation du mutex\n");
        free(mon_pub);
        exit(EXIT_FAILURE);
    }
    if (pthread_cond_init(&mon_pub->condition_appels,NULL) != 0){
        fprintf(stderr,"Erreur d'initialisation de la condition\n");
        pthread_mutex_destroy(&mon_pub->mutex);
        free(mon_pub);
        exit(EXIT_FAILURE);
    }

    mon_pub->les_serveurs = malloc(sizeof(t_serveur*) * 2);
    for (unsigned int i = 0; i < 2; i++) {
        mon_pub->les_serveurs[i] = serveur_nouveau(i, mon_pub);
        pthread_create(&mon_pub->les_serveurs[i]->thread, NULL, serveur_travailler, mon_pub->les_serveurs[i]);
    }
    pthread_create(&mon_pub->thread_videur, NULL, surveiller_clients, mon_pub);



    int liaison = bind(mon_pub->socket_accueil,(struct sockaddr *)(&(mon_pub->adresse_ip)),sizeof(mon_pub->adresse_ip));
    if (liaison < 0){
        fprintf(stderr,"Erreur de liaison port / adresse IP du serveur\n");
        fermer_pub(mon_pub);
        exit(EXIT_FAILURE);
    }
    printf("Ouverture du pub ! \n");
    return mon_pub;
}


void ouvrir_pub(t_pub* mon_pub) {
    printf("Ouverture du pub !\n");
    if (listen(mon_pub->socket_accueil, 5) == -1) {
        perror("Erreur listen");
        ecrire_log("logs/pub.log", 0, "Erreur, le pub ne peut pas ouvrir.", "");
        return;
    }
    ecrire_log("logs/pub.log", mon_pub->port, "Pub ouvert, en attente de clients sur le port", "");
    while (1) {
        printf("J'attends des clients (venez stp)...\n");
        struct sockaddr_in adresse_client;
        socklen_t taille_adresse = sizeof(adresse_client);
        int socket_client = accept(mon_pub->socket_accueil,(struct sockaddr*) &adresse_client,&taille_adresse);
        if (socket_client == -1) {
            perror("Erreur accept (ouvrir_pub)");
            continue;
        }
        printf("Ding dong ding dong !! Un client vient de se connecter !\n");
        ecrire_log("logs/pub.log", socket_client, "Nouveau client connecté depuis", inet_ntoa(adresse_client.sin_addr));
        t_client_thread* infos = malloc(sizeof(t_client_thread));
        if (infos == NULL) {
            perror("Erreur malloc (ouvrir pub)\n");
            close(socket_client);
            continue;
        }
        infos->socket_client = socket_client;
        infos->le_pub = mon_pub;
        infos->sa_table = NULL;
        pthread_t thread;
        if (pthread_create(&thread, NULL, recevoir_client, infos) != 0) {
            perror("Erreur pthread_create (ouvrir_pub)\n");
            ecrire_log("logs/pub.log", socket_client, "Création du thread du client échouée.", "");
            free(infos);
            close(socket_client);
            continue;
        }
        // pthread_detach(thread);
    }
}


void envoyer_message(int socket_client,const char* message){
    if(message){
        write(socket_client,message,strlen(message) + 1);
    }
}

void fermer_pub(t_pub* pub) {
    if (pub != NULL) {
        close(pub->socket_accueil);
        fermer_barman(pub->le_barman);
        pthread_cond_destroy(&pub->condition_appels);
        pthread_mutex_destroy(&pub->mutex);
        free(pub->file_appels);
        free(pub);
      
    }
}

void envoyer_tables_libres(t_pub* le_pub, int socket_client) {
    char buffer_reponse[256];
    strcpy(buffer_reponse, "TABLES_LIBRES:");
    strcat(buffer_reponse, le_pub->les_tables[0]->nom);
    for(unsigned int i = 1 ; i < le_pub->nb_tables ; i++) {
        strcat(buffer_reponse, ";");
        strcat(buffer_reponse, le_pub->les_tables[i]->nom);
    }
    write(socket_client, buffer_reponse, strlen(buffer_reponse) + 1);
}

void envoyer_message_table(t_client_thread* le_client, char* le_message) {
    if(le_client->sa_table == NULL) {
        write(le_client->socket_client, "Impossible d'envoyer un message si le client n'est pas assis.", 62);
        return;
    }
    char buff_reponse[256];
    strcpy(buff_reponse, "MESSAGE:");
    strcat(buff_reponse, le_message);
    for(unsigned int i = 0 ; i < le_client->sa_table->nb_clients ; i++) {
        write(le_client->sa_table->clients[i], buff_reponse, strlen(buff_reponse) + 1);
    }
}

void envoyer_produits(t_client_thread* le_client) {
    char buff_reponse[256];
    strcpy(buff_reponse, "BOISSONS:");
    strcat(buff_reponse, le_client->le_pub->les_produits[0]->nom);
    for(unsigned int i = 1 ; i < le_client->le_pub->nb_produits ; i++) {
        strcat(buff_reponse, ";");
        strcat(buff_reponse, le_client->le_pub->les_produits[i]->nom);
    }
    write(le_client->socket_client, buff_reponse, strlen(buff_reponse) + 1);
}

void installer_client(char* nom_table,t_client_thread* infos_client){
    pthread_mutex_lock(&infos_client->le_pub->mutex);
    for(unsigned int i = 0 ; i < infos_client->le_pub->nb_tables ; i++){
        if(strcmp(nom_table,infos_client->le_pub->les_tables[i]->nom) == 0){
            recevoir_client_table(infos_client->le_pub->les_tables[i],infos_client->socket_client);
            infos_client->sa_table = infos_client->le_pub->les_tables[i];
            pthread_mutex_unlock(&infos_client->le_pub->mutex);
            envoyer_message(infos_client->socket_client,"INSTALLATION:OK");
            return;
        }
    }
    pthread_mutex_unlock(&infos_client->le_pub->mutex);
    envoyer_message(infos_client->socket_client,"INSTALLATION:PAS_OK");
}

void commander_boisson(char* nom_boisson, t_client_thread* infos_client){
    t_table* la_table = infos_client->sa_table;
    if(la_table == NULL){
        envoyer_message(infos_client->socket_client, "REPONSE_COMMANDE:PAS_OK"); 
        return;
    }

    pthread_mutex_lock(&infos_client->le_pub->mutex);

    for(unsigned int i = 0 ; i < infos_client->le_pub->nb_produits ; i++){

        if(strcmp(nom_boisson, infos_client->le_pub->les_produits[i]->nom) == 0 && la_table->nb_commandes < (int) la_table->nb_clients)
        {
            if(infos_client->le_pub->les_produits[i]->quantite == 0){
                pthread_mutex_unlock(&infos_client->le_pub->mutex);
                envoyer_message(infos_client->socket_client, "REPONSE_COMMANDE:RUPTURE");
                printf("[PUB] Client %d (%s) : %s en rupture de stock, commande refusée\n", infos_client->socket_client, la_table->nom, nom_boisson);
                ecrire_log("logs/pub_clients.log", infos_client->socket_client, "Commande refusée (rupture) :", nom_boisson);
                return;
            }
            la_table->les_commandes_en_cours[la_table->nb_commandes] = nouvelle_commande(infos_client->socket_client, infos_client->le_pub->les_produits[i]);
            la_table->nb_commandes++;
            noter_commande_client(la_table, infos_client->socket_client);
            pthread_mutex_unlock(&infos_client->le_pub->mutex);

            envoyer_message(infos_client->socket_client, "REPONSE_COMMANDE:OK");

            printf("[PUB] Client %d (%s) a commandé : %s\n", infos_client->socket_client, la_table->nom, nom_boisson);
            ecrire_log("logs/pub_clients.log", infos_client->socket_client, "Commande déposée :", nom_boisson);

            return;
        }
    }
    pthread_mutex_unlock(&infos_client->le_pub->mutex);

    envoyer_message(infos_client->socket_client, "REPONSE_COMMANDE:PAS_OK");
}


void appeler_serveur_pub(t_client_thread* infos_client){
    t_table* la_table = infos_client->sa_table;
    if(la_table == NULL){
        envoyer_message(infos_client->socket_client, "REPONSE_SERVEUR:PAS_OK");
        return;
    }

    pthread_mutex_lock(&infos_client->le_pub->mutex);
    int res = appeler_serveur_table(infos_client->le_pub, la_table);
    pthread_mutex_unlock(&infos_client->le_pub->mutex);

    if (res != 0) {
        envoyer_message(infos_client->socket_client, "REPONSE_SERVEUR:PAS_ASSEZ_DE_COMMANDES");
        return;
    }
    envoyer_message(infos_client->socket_client, "REPONSE_SERVEUR:OK");
    printf("[PUB] %s a appelé un serveur\n", la_table->nom);
    ecrire_log("logs/pub_clients.log", infos_client->socket_client, "Serveur appelé par", la_table->nom);
}



















void quitter_table_pub(t_client_thread* infos_client){
    t_table* la_table = infos_client->sa_table;
    if(la_table == NULL){
        envoyer_message(infos_client->socket_client, "QUITTER_TABLE:PAS_OK");
        return;
    }

    pthread_mutex_lock(&infos_client->le_pub->mutex);
    if(client_est_a_table(la_table, infos_client->socket_client)) {
        liberer_client_table(la_table, infos_client->socket_client);
    }
    infos_client->sa_table = NULL;
    pthread_mutex_unlock(&infos_client->le_pub->mutex);

    envoyer_message(infos_client->socket_client, "QUITTER_TABLE:OK");
    printf("[PUB] Client %d a quitté %s\n", infos_client->socket_client, la_table->nom);
    ecrire_log("logs/pub_clients.log", infos_client->socket_client, "A quitté la", la_table->nom);
}

void* recevoir_client(void* socket_client) {
    printf("Je suis rentré dans recevoir_client\n");
    t_client_thread* info_client = (t_client_thread*) socket_client;
    //t_pub* mon_pub = info_client->le_pub;
    char buffer[256];
    ecrire_log("logs/pub_clients.log", info_client->socket_client, "Début du thread client.", "");
    // int ligne_lus;
    int connexion_active = 1;
    while (connexion_active){
        // ligne_lus = 0;
        // while(ligne_lus < 255){
        //     if(read(info_client->socket_client,&caractere,1) <= 0){
        //         connexion_active = 0;
        //         break;
        //     } else if (caractere == '\0'){
        //         break;
        //     }
        //     buffer[ligne_lus++] = caractere;
        //     buffer[ligne_lus] = '\0';
        //     printf("%s\n",buffer);
        // }
        int nb_lus = read(info_client->socket_client, buffer, 255);
        if (nb_lus <= 0) {
            ecrire_log("logs/pub_clients.log", info_client->socket_client, "Client déconnecté.", "");
            connexion_active = 0;
            break;
        } else {
            buffer[nb_lus] = '\0';
            ecrire_log("logs/pub_clients.log", info_client->socket_client, "Requête reçue :", buffer);
        }
        if(!connexion_active){
            break;
        }
        if (commence_par(buffer, "REQUEST_TABLES_LIBRES")){
            envoyer_tables_libres(info_client->le_pub, info_client->socket_client);
            ecrire_log("logs/pub_clients.log", info_client->socket_client, "Tables libres envoyées.", "");
        }
        if(commence_par(buffer, "MESSAGE:")) {
            envoyer_message_table(info_client, buffer + 8);
            // Ecrire log
        }
        if(commence_par(buffer, "REQUEST_BOISSONS_DISPO")) {
            envoyer_produits(info_client);
        }
        if(commence_par(buffer,"REQUEST_INSTALLATION")){
            installer_client(buffer + 21,info_client);
        }
        if(commence_par(buffer, "REQUEST_COMMANDE:")){
            commander_boisson(buffer + 17, info_client);
        }
        if(commence_par(buffer, "REQUEST_SERVEUR")){
            appeler_serveur_pub(info_client);
        }
        if(commence_par(buffer, "REQUEST_QUITTER_TABLE")){
            quitter_table_pub(info_client);
        }
    }
    
    // Le client est parti ou a été renvoyé : on libère sa place
    pthread_mutex_lock(&info_client->le_pub->mutex);
    if(info_client->sa_table != NULL && client_est_a_table(info_client->sa_table, info_client->socket_client)) {
        liberer_client_table(info_client->sa_table, info_client->socket_client);
    }
    pthread_mutex_unlock(&info_client->le_pub->mutex);
    close(info_client->socket_client);

    ecrire_log("logs/pub_clients.log", info_client->socket_client, "Fin du thread client.", "");
    free(info_client);
    return NULL;
}

void* surveiller_clients(void* le_pub) {
    t_pub* mon_pub = (t_pub*) le_pub;
    while (1) {
        sleep(5);
        pthread_mutex_lock(&mon_pub->mutex);
        for (unsigned int i = 0; i < mon_pub->nb_tables; i++) {
            t_table* la_table = mon_pub->les_tables[i];

            // Minuteur : tout le monde a commandé depuis DELAI_APPEL_AUTO s -> la table appelle un serveur
            if (la_table->nb_clients > 0 && la_table->nb_commandes == (int) la_table->nb_clients) {
                time_t plus_recente = 0;
                for (unsigned int j = 0; j < la_table->nb_clients; j++) {
                    if (la_table->derniere_commande[j] > plus_recente) {
                        plus_recente = la_table->derniere_commande[j];
                    }
                }
                if (!la_table->serveur_appele && time(NULL) - plus_recente >= DELAI_APPEL_AUTO) {
                    appeler_serveur_table(mon_pub, la_table); // un seul appel tant qu'aucun serveur n'a pris les commandes
                    printf("[PUB] %s appelle un serveur (appel auto)\n", la_table->nom);
                }
            }

            // Passage spontané : un client ne commande plus depuis DELAI_PASSAGE_SERVEUR s -> un serveur vient le voir
            if (!la_table->passage_demande) {
                for (unsigned int j = 0; j < la_table->nb_clients; j++) {
                    if (!la_table->passage_fait[j] && time(NULL) - la_table->derniere_commande[j] > DELAI_PASSAGE_SERVEUR) {
                        la_table->passage_demande = 1;
                        serveur_appeler(mon_pub, la_table); // sans condition sur les commandes (ne fait rien si un serveur vient déjà)
                        printf("[PUB] Un serveur va passer à la %s\n", la_table->nom);
                        break;
                    }
                }
            }

            for (unsigned int j = 0; j < la_table->nb_clients; j++) {
                if (time(NULL) - la_table->derniere_commande[j] > DELAI_AUCUNE_CONSO) {
                    int socket_client = la_table->clients[j];
                    // MSG_NOSIGNAL : pas de plantage du pub si le client est déjà parti
                    send(socket_client, "RENVOYE", 8, MSG_NOSIGNAL);
                    liberer_client_table(la_table, socket_client);
                    shutdown(socket_client, SHUT_RDWR); // débloque le read() du thread recevoir_client
                    ecrire_log("logs/pub_clients.log", socket_client, "Client renvoyé (ne consomme pas) de la", la_table->nom);
                    j--; // liberer_client_table a mis un autre client à l'indice j
                }
            }
        }
        pthread_mutex_unlock(&mon_pub->mutex);
    }
    return NULL;
}