#include <stdio.h>
#include <stdlib.h>
#include "../include/carte.h"

#define NB_PRODUITS_CARTE 5

t_produit** creer_carte(unsigned int* nb_produits) {
    t_produit** carte = malloc((NB_PRODUITS_CARTE + 1) * sizeof(t_produit*));
    if (carte == NULL) {
        fprintf(stderr, "Allocation de la carte echouee.\n");
        return NULL;
    }

    carte[0] = produit_nouveau(0, "Biere", "Tirer la pression", 2);
    carte[1] = produit_nouveau(1, "Mojito", "Rhum, menthe, citron, sucre", 5);
    carte[2] = produit_nouveau(2, "Cafe", "Expresso", 1);
    carte[3] = produit_nouveau(3, "Coca", "Verser dans un verre", 1);
    carte[4] = produit_nouveau(5, "Limonade", "Citron, eau gazeuse, sucre", 3);
    carte[NB_PRODUITS_CARTE] = NULL;

    for (unsigned int i = 0; i < NB_PRODUITS_CARTE; i++) {
        if (carte[i] == NULL) {
            fprintf(stderr, "Creation du produit %u echouee.\n", i);
            for (unsigned int j = 0; j < NB_PRODUITS_CARTE; j++) {
                produit_liberer(carte[j]);
            }
            free(carte);

            return NULL;
        }
    }
    
    carte[0]->quantite = 8; // Biere
    carte[1]->quantite = 20; // Mojito
    carte[2]->quantite = 8; // Cafe
    carte[3]->quantite = 12; // Coca
    carte[4]->quantite = 9; // Limonade

    if (nb_produits != NULL) {
        *nb_produits = NB_PRODUITS_CARTE;
    }
    return carte;
}

void liberer_carte(t_produit** la_carte) {
    if (la_carte == NULL) {
        fprintf(stderr, "Liberation d'une carte NULL.\n");
        exit(EXIT_FAILURE);
    }
    for (unsigned int i = 0; la_carte[i] != NULL; i++) {

        produit_liberer(la_carte[i]);
    }

    free(la_carte);
}
