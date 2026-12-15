#ifndef TABLE_H
#define TABLE_H

#include "commande.h"

enum etat_table {
    LIBRE,
    OCCUPEE,
    COMPLETE,
};

typedef struct s_table {
    unsigned int id;
    char* nom;
    unsigned int capacite_maximale;
    unsigned int nb_clients;
    int* clients;
    enum etat_table etat;
    int nb_commandes;
    t_commande** les_commandes_en_cours;
    struct s_pub* le_pub;
} t_table;

/**
 * Instancie une nouvelle table en mémoire
 * @param id l'id de la table
 * @param capacite_maximale le nombre maximum de clients qui pourront s'asseoir à cette table
 * @return un pointeur vers la table ainsi crée
 */
t_table* nouvelle_table(unsigned int id, char* nom, unsigned int capacite_maximale);

/**
 * La table concernée ajoute le client à ajouter dans la liste de ses clients et modifie son état en conéquent
 * @param la_table un pointeur vers la table recevant le client
 * @param socket_client un socket de communication vers le client à recevoir
 * @return 0 si la reception du client est un succès, 1 sinon
 */
int recevoir_client_table(t_table* la_table, int socket_client);

/**
 * Libere le client à libérer de la table concernée, detruit également toutes les commandes relatives à celui-ci dans la liste des commandes de la table
 * @param la_table un pointeur vers la table libérant le client
 * @param socket_a_liberer un socket de communication vers le client à libérer
 * @return 0 si la libération du client est un succès, 1 sinon
 */
int liberer_client_table(t_table* la_table, int socket_a_liberer);

/**
 * Appelle un serveur à la table pour que celui-ci prenne les commandes des clients de cette dernière
 * @param la_table la table appelant le serveur
 * @return /
 */
int appeler_serveur_table(struct s_pub* le_pub, t_table* la_table);

/**
 * Envoie à chacun des clients assis à la table la boisson qu'il a commandé si celle-ci est disponible dans la livraison
 * @param la_table la table recevant la livraison
 * @param la_livraison une liste de pointeurs vers des commandes reçues
 * @return /
 */
void recevoir_livraison_table(t_table* la_table, t_commande** la_livraison);

/**
 * Libère la table passée en paramètre de la mémoire ainsi que ses clients et ses commandes
 * @param la_table la table à libérer
 * @return /
 */
void liberer_table(t_table* la_table); // liberer de la mémoire

#endif