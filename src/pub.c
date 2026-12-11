#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include "../include/pub.h"


t_pub* nouveau_pub(unsigned int port){
    t_pub* mon_pub = malloc(sizeof(t_pub));
    if(mon_pub == NULL){
        fprintf(stderr,"Allocation de mémoire du pub échouée.");
        exit(EXIT_FAILURE);
    }

    mon_pub->socket_accueil = socket(PF_INET,SOCK_STREAM,0);

    if(mon_pub->socket_accueil == -1){
        fprintf(stderr,"Ouverture du socket pub échouée.");
        exit(EXIT_FAILURE);
    }
    mon_pub->port = port;

    mon_pub->adresse_ip.sin_addr.s_addr = INADDR_ANY; // Il écoutera partout comme ça
    mon_pub->adresse_ip.sin_family = AF_INET;
    mon_pub->adresse_ip.sin_port = htons(port);

    int liaison = bind(mon_pub->socket_accueil,(struct sockaddr *)(&(mon_pub->adresse_ip)),sizeof(mon_pub->adresse_ip));
    if (liaison < 0){
        fprintf(stderr,"Erreur de liaison port / adresse IP du serveur");
        fermer_pub(mon_pub);
        exit(EXIT_FAILURE);
    }
    printf("Ouverture du pub ! \n");
    return mon_pub;
}


void ouvrir_pub(t_pub* le_pub){
    printf("Je m'apprête à attendre un client\n");
    listen(le_pub->socket_accueil,8); // écoute dans le tuyau
    long int client = accept(le_pub->socket_accueil,NULL,NULL); // attend un connexion
    printf("En attente de clients. \n");
    if(client < 0){
        fprintf(stderr,"Echec de connexion du client vers le serveur (côté serveur)\n");
        exit(EXIT_FAILURE);
    }
    printf("Un nouveau client est entré.\n");
    recevoir_client((void*) client);
}


void fermer_pub(t_pub* pub) {
    if (pub != NULL) {
        close(pub->socket_accueil);
        free(pub);
    }
}

void* recevoir_client(void* socket_client) {
    long int mon_socket = (long int) socket_client;
    printf("En construction... (mon_socket : %ld)", mon_socket);
    return NULL;
}