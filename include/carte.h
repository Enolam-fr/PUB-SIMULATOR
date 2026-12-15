#ifndef CARTE_H
#define CARTE_H

#include "produit.h"

/* Crée la carte du pub : tableau de produits terminé par NULL. *nb_produits reçoit le nombre de produits. */
t_produit** creer_carte(unsigned int* nb_produits);

/* Libère tous les produits puis le tableau. */
void liberer_carte(t_produit** la_carte);

#endif
