#ifndef TABLE_H
#define TABLE_H

#include <time.h>
#include "commande.h"

enum etat_table {
    LIBRE,
    OCCUPEE,
    COMPLETE,
};

// Etape du service à la table (indépendante du nombre de clients assis)
enum etape_table {
    PRISE_DE_COMMANDE,      // les clients choisissent leurs boissons
    RECEPTION_SERVEUR,      // un serveur a été appelé et vient à la table
    COMMANDES_EN_COURS,     // le serveur a pris les commandes, le barman les prépare
    LIVRAISON_TABLE,        // le serveur sert les boissons
};

typedef struct s_table {
    unsigned int id;
    char* nom;
    unsigned int capacite_maximale;
    unsigned int nb_clients;
    int* clients;
    time_t* derniere_commande; // heure de la dernière commande de chaque client (même indice que clients)
    enum etat_table etat;
    enum etape_table etape;
    int nb_commandes;
    int* passage_fait; // 1 si le serveur est déjà passé voir ce client depuis sa dernière commande (même indice que clients)
    int passage_demande; // 1 si un serveur doit passer à la table pour un client inactif
    int serveur_appele; // 1 entre l'appel et la prise des commandes par un serveur
    struct s_client_thread* demandeur; // client qui demande à s'asseoir (NULL si aucune demande en cours)
    time_t debut_demande; // heure de la demande d'installation en cours
    int* a_accepte; // 1 si le client a accepté le demandeur (même indice que clients)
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

/**
 * Indique si le client est assis à la table
 * @param la_table la table concernée
 * @param socket_client le socket du client cherché
 * @return 1 si le client est à la table, 0 sinon
 */
int client_est_a_table(t_table* la_table, int socket_client);

/**
 * Note l'heure de la dernière commande du client
 * @param la_table la table du client
 * @param socket_client le socket du client qui vient de commander
 */
void noter_commande_client(t_table* la_table, int socket_client);

int ajouter_commande(t_table* la_table, int socket_commandeur, t_produit* produit);

/**
 * Indique si tous les clients assis ont accepté le demandeur
 * @param la_table la table concernée
 * @return 1 si tout le monde a accepté (ou si la table est vide), 0 sinon
 */
int tous_ont_accepte(t_table* la_table);

/**
 * Change l'étape du service à la table et l'affiche côté pub
 * @param la_table la table concernée
 * @param nouvelle_etape la nouvelle étape
 * @return /
 */
void changer_etape_table(t_table* la_table, enum etape_table nouvelle_etape);

#endif