#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/produit.h"

t_produit* nouveau_produit(unsigned int id, char* nom, char* recette, unsigned int temps_de_preparation) {
    t_produit* res = malloc(sizeof(t_produit));
    if (res == NULL) {
        fprintf(stderr, "Allocation du produit %s echouee.\n", nom);
        return NULL;
    }

    res->id = id;
    res->nom = strdup(nom);
    res->recette = strdup(recette);
    res->temps_de_preparation = temps_de_preparation;

    if (res->nom == NULL || res->recette == NULL) {
        fprintf(stderr, "Copie du nom ou de la recette de %s echouee.\n", nom);
        liberer_produit(res);
        return NULL;
    }
    return res;
}

void liberer_produit(t_produit* le_produit) {
    if (le_produit == NULL) {
        fprintf(stderr, "Liberation d'un produit NULL.\n");
        return;
    }
    free(le_produit->nom);
    free(le_produit->recette);
    free(le_produit);
}
