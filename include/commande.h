#ifndef COMMANDE_H
#define COMMANDE_H

#include "produit.h"

typedef struct s_comande {
    int le_client;
    t_produit* le_produit;
} t_commande;

t_commande* nouvelle_commande(int le_client, t_produit* le_produit);

void liberer_commande(t_commande** la_commande);

#endif
