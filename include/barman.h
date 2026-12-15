#ifndef BARMAN_H
#define BARMAN_H
#include <pthread.h> 
#include "serveur.h"
#include "commande.h"
#include "produit.h"

struct s_serveur;

typedef struct s_commande_barman {
    t_commande* commande;
    struct s_serveur* serveur;
} t_commande_barman;

typedef struct s_barman {
    pthread_t thread;
    t_commande_barman** commandes_en_attente;
    int nb_commandes;
    t_produit** stock;
    int nb_produits;
    pthread_mutex_t mutex;
    int actif;
} t_barman;



/**
 * Instancie un nouvel objet barman
 * @return -> un objet barman
 */

t_barman* nouveau_barman();

/**
 * A executer en thread pour faire travailler plusieurs barman. 
 * Vérifie si une commande est arrivé, (sinon il attend), vérifie ensuite que la commande est réalisable (vérifier le stock),
 *  si oui retire le nombre de produits nécessaire au stock et informe un serveur que la commande est prête. PS : Si le stock est insuffisant, le barman lèvera un message d'erreur ne faisant pas arrêté le programme.
 * @param -> un objet barman
 */
void* travailler_barman(void* arg);

/**
 * Permet aux serveur de transmettre leurs commandes au barman
 * @return Int pour indiquer si l'opération a réussi
 * @param barman : un objet barman
 * @param commane : la commande a lui passé
 * @param serveur : la provenance de la commande (serveur)
 */
int ajouter_commande_barman(t_barman* barman, t_commande* commande,struct s_serveur* serveur);

// Arrêter et libérer le barman
void fermer_barman(t_barman* barman);

#endif