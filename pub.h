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

/**
 * Crée et initialise un nouveau pub (serveur).
 *
 * @param port Port sur lequel le serveur écoutera les connexions.
 * @return Pointeur vers le serveur créé.
 */
t_pub* nouveau_pub(unsigned int port);

/**
 * Ouvre le pub (serveur) et le met en écoute des connexions entrantes.
 *
 * @param le_pub Pointeur vers le serveur à ouvrir.
 */
void ouvrir_pub(t_pub* le_pub);

/**
 * Attend et réceptionne la connexion d'un client.
 *
 * Fonction destinée à être exécutée dans un thread.
 *
 * @param socket_client Pointeur vers le socket du client.
 * @return NULL à la fin de l'exécution du thread.
 */
void* recevoir_client(void* socket_client);

/**
 * Ferme le serveur et libère les ressources associées.
 *
 * @param le_pub Pointeur vers le serveur à fermer.
 */
void fermer_pub(t_pub* le_pub);


#endif*