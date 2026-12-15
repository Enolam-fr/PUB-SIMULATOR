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

/**
 * Instancie un nouveau client
 * @param /
 * @return un pointeur vers le t_client instancié
 * @warning utilisation de malloc : il faut libérer le client instancié avec detruire_client après utilisation
 */
t_client* nouveau_client();

/**
 * Demande à l'utilisateur : 
 * - une adresse IP
 * - un port
 * puis connecte son client à cette adresse précisément en créant son paramètre socket ainsi que son paramètre adresse_ip_pub.
 * @param le_client le client à connecter
 * @return /
 */
void initier_connexion(t_client* le_client);

/**
 * Déconnecte le client du pub en fermant son socket
 * @param le_client le client à déconnecter
 * @return /
 */
void quitter_pub(t_client* le_client);

/**
 * Demande au pub la liste des tables libres
 * @param le_client le client demandeur
 * @return /
 */
void demander_tables_libres(t_client* le_client);

/**
 * Affiche la liste des tables libres du pub d'une manière claire pour l'utilisateur dans la sortie standard
 * @param reponse la liste des tables libres sous forme de gros bloc de texte séparé par des ';'
 * @return /
 */
void recevoir_tables_libres(char* reponse);

/**
 * Envoie au pub la table choisie par un client pour s'installer
 * @param le_client le_client demandeur
 * @param table_choisie le nom de la table que le client a choisi pour s'installer
 * @return /
 */
void s_installer(t_client* le_client, char* table_choisie);

/**
 * Affiche dans la sortie standard si oui ou non l'installation sur la table choisie a réussi
 * @param reponse la reponse du serveur
 * @return /
 */
void recevoir_reponse_installation(char* reponse);

/**
 * Demande au pub la liste des boissons disponibles
 * @param le_client le client demandeur
 * @return /
 */
void demander_boissons_disponibles(t_client* le_client);

/**
 * Affiche la liste des boissons disponibles du pub d'une manière claire pour l'utilisateur dans la sortie standard
 * @param reponse la liste des boissons disponibles sous forme de gros bloc de texte séparé par des ';'
 * @return /
 */
void recevoir_boissons_disponibles(char* reponse);

/**
 * Transmet au pub la boisson choisie par le client - qui ne sera prise en compte qu'à partir du moment où un serveur passera à la table du client
 * @param le_client le client passant la commande
 * @param boisson_choisie la boisson choisie par le client
 * @return /
 */
void passer_commande(t_client* le_client, char* boisson_choisie);

/**
 * Affiche la réponse du pub au passage d'une commande dans la sortie standard
 * @param reponse la reponse du pub
 * @return /
 */
void recevoir_reponse_commande(char* reponse);

/**
 * Appelle un serveur afin que celui-ci prenne les commandes de l'ensemble de la table
 * @param le_client le client appelant le serveur
 * @return /
 */
void appeler_serveur(t_client* le_client);

/**
 * Demande au pub de quitter sa table (le client reste dans le pub)
 * @param le_client le client qui quitte sa table
 * @return /
 */
void quitter_table(t_client* le_client);

/**
 * Envoie au pub le vote du client sur la demande d'installation en cours à sa table
 * @param le_client le client qui vote
 * @param accepte 1 pour accepter le nouvel arrivant, 0 pour le refuser (veto)
 * @return /
 */
void voter(t_client* le_client, int accepte);

/**
 * Affiche qu'un nouveau client demande à s'asseoir à la table
 * @param le_demandeur l'identifiant du client qui demande
 * @return /
 */
void recevoir_demande_installation(char* le_demandeur);

/**
 * Affiche la réponse du pub concernant un vote
 * @param reponse la réponse brute du pub
 * @return /
 */
void recevoir_reponse_vote(char* reponse);

/**
 * Affiche la reponse du pub à la demande de quitter la table
 * @param reponse la reponse du pub
 * @return /
 */
void recevoir_reponse_quitter_table(char* reponse);

/**
 * Affiche la reponse du pub à l'appel d'un serveur dans la sortie standard
 * @param reponse la reponse du pub
 * @return /
 */
void recevoir_reponse_appel_serveur(char* reponse);

/**
 * Envoie un message dans le salon de discussion de la table
 * @param le_client le client envoyant le message
 * @param le_message le message à envoyer
 * @return /
 */
void discuter(t_client* le_client, char* le_message);

/**
 * Ecris le message reçu du salon de dicussion dans la sortie standart
 * @param le_message le message reçu
 * @return /
 */
void recevoir_message(char* le_message);

/**
 * Ecris un message dans la sortie standard confirmant que le client a bien reçu sa commande
 * @param la_commande la commande reçue
 * @return /
 */
void recevoir_commande(char* la_commande);

/**
 * Libère le client en mémoire et remet son pointeur à NULL
 * @param le_client un pointeur vers un pointeur vers un client à détruire en mémoire
 * @return /
 */
void detruire_client(t_client** le_client);

#endif