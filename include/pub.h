#ifndef PUB_H
#define PUB_H

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>
#include "produit.h"
#include "carte.h"
#include "table.h"
#include "barman.h"
#include "commande.h"

#define DELAI_AUCUNE_CONSO 120 
#define DELAI_PASSAGE_SERVEUR 30 // secondes sans commande avant que le serveur passe demander au client s'il reprend quelque chose
#define DELAI_APPEL_AUTO 5 // secondes après la dernière commande avant que la table appelle un serveur d'elle-même
#define DELAI_DEPLACEMENT_DEFAUT 5 // valeur initiale du délai de déplacement d'un serveur (secondes)
#define DELAI_VOTE 30 // secondes sans veto avant que le nouvel arrivant soit accepté d'office


typedef struct s_pub {
    int socket_accueil;
    unsigned int port;
    struct sockaddr_in adresse_ip;
    t_table** les_tables;
    unsigned int nb_tables;
    t_table** file_appels;
    unsigned int nb_appels;
    pthread_cond_t condition_appels;
    t_produit** les_produits;
    unsigned int nb_produits;
    pthread_mutex_t mutex;
    t_barman* le_barman;
    t_serveur** les_serveurs;
    pthread_t thread_videur;
} t_pub;


typedef struct s_client_thread {
    int socket_client;
    t_pub* le_pub;
    t_table* sa_table;
} t_client_thread;

/**
 * Crée et initialise un nouveau pub (serveur).
 *
 * @param port Port sur lequel le serveur écoutera les connexions.
 * @return Pointeur vers le serveur créé.
 */
t_pub* nouveau_pub(unsigned int port, unsigned int nb_tables);


/**
 * Ouvre le pub (serveur) et le met en écoute des connexions entrantes en attente d'un client. Une fois connecté il déclenche recevoir_client().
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
 * Thread qui renvoie du pub les clients qui ne consomment pas
 * @param le_pub un pointeur vers le pub surveillé
 */
void* surveiller_clients(void* le_pub);

void* recevoir_client_thread(void* le_pub);

/**
 * Ferme le serveur et libère les ressources associées.
 *
 * @param le_pub Pointeur vers le serveur à fermer.
 */
void fermer_pub(t_pub* le_pub);


void commander_boisson(char* nom_boisson, t_client_thread* infos_client);

/**
 * Retire le client de sa table sans le deconnecter du pub
 * @param infos_client le client qui quitte sa table
 * @return /
 */
void quitter_table_pub(t_client_thread* infos_client);

int toutes_tables_vides(t_pub* le_pub);

/**
 * Enregistre le vote (OUI ou NON) d'un client assis sur la demande d'installation en cours à sa table.
 * Un seul NON suffit à refuser le nouvel arrivant (veto).
 * @param choix "OUI" ou "NON"
 * @param infos_client le client qui vote
 * @return /
 */
void voter_installation(char* choix, t_client_thread* infos_client);

#endif