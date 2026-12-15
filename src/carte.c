#include <stdio.h>
#include <stdlib.h>
#include "../include/carte.h"

typedef struct {
    char* nom;
    char* recette;
    unsigned int temps;
} t_modele;

static const t_modele MODELES[] = {
    {"Biere",    "Tirer la pression",            2},
    {"Mojito",   "Rhum, menthe, citron, sucre",  5},
    {"Cafe",     "Expresso",                     1},
    {"Coca",     "Verser dans un verre",         1},
    {"Whisky",   "Servir sec",                   2},
    {"Limonade", "Citron, eau gazeuse, sucre",   3},
};

t_produit** creer_carte(unsigned int* nb_produits) {
    unsigned int nb = sizeof(MODELES) / sizeof(MODELES[0]);
    t_produit** carte = malloc((nb + 1) * sizeof(t_produit*));
    if (carte == NULL) {
        fprintf(stderr, "Allocation de la carte echouee.\n");
        return NULL;
    }

    for (unsigned int i = 0; i < nb; i++) {
        carte[i] = nouveau_produit(i, MODELES[i].nom, MODELES[i].recette, MODELES[i].temps);
        if (carte[i] == NULL) {
            carte[i] = NULL;
            liberer_carte(carte);
            return NULL;
        }
    }
    carte[nb] = NULL;

    if (nb_produits != NULL) *nb_produits = nb;
    return carte;
}

void liberer_carte(t_produit** la_carte) {
    if (la_carte == NULL) return;
    for (unsigned int i = 0; la_carte[i] != NULL; i++) {
        liberer_produit(la_carte[i]);
    }
    free(la_carte);
}
