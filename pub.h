#ifndef PUB_H
#define PUB_H

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

typedef struct s_pub {
    int socket_accueil;
    unsigned int port;
    struct sockaddr_in adresse_ip;
} t_pub;

t_pub* nouveau_pub(unsigned int port);

void ouvrir_pub(t_pub* le_pub);

void* recevoir_client(void* socket_client);

void fermer_pub(t_pub* le_pub);

#endif