#ifndef COMMANDE_H
#define COMMANDE_H

#include "produit.h"

typedef struct s_commande {
    int le_client;
    t_produit* le_produit;
    struct s_serveur* le_serveur;
    int en_rupture;
} t_commande;

/**
 * Instancie une nouvelle commande à partir des paramètres donnés
 * @param le_client un descripteur de fichier représentant un client
 * @param le_produit un pointeur vers le produit de la commande (exemple : une bière)
 * @return un pointeur vers la commande ainsi crée
 */
t_commande* nouvelle_commande(int le_client, t_produit* le_produit);

/**
 * Libère une commande et met le pointeur vers celle-ci à NULL
 * @param la_commande un pointeur vers un pointeur vers la commande à libérer
 * @return /
 * @warning ne libère pas le produit associé
 */
void liberer_commande(t_commande** la_commande);

#endif
