#ifndef CLIENT_H
#define CLIENT_H

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

typedef struct s_client {
    int socket; // socket du client vers le serveur (file-descriptor)
    struct sockaddr_in* adresse_ip_pub; // l'adresse IP du Pub auquel le client est connecté
} t_client;

// Construit un nouveau client
t_client* nouveau_client();

void initier_connexion(t_client* le_client);

void quitter_pub(t_client* le_client);

char** demander_tables_libres(t_client* le_client);

void s_installer(t_client* le_client, char* table_choisie);

char** demander_boissons_disponibles(t_client* le_client);

void appeler_serveur(t_client* le_client);

void passer_commande(t_client* le_client, char* boisson_choisie);

void discuter(t_client* le_client, char* le_message);

void recevoir_commande(t_client* le_client);

void detruire_client(t_client** le_client);

#endif