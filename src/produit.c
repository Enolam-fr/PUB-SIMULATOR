#include <stdio.h>
#include <stdlib.h>
#include "../include/produit.h"

t_produit* produit_nouveau(unsigned int id, const char* nom, const char* recette, unsigned int temps_prepa) {

    t_produit* res = malloc(sizeof(t_produit));

    if (res == NULL) {
        fprintf(stderr, "Allocation du produit %s échouée.\n", nom);
        return NULL;
    }

    res->id = id;
    res->nom = nom;
    res->recette = recette;
    res->quantite = 0;
    res->temps_prepa = temps_prepa;
    return res;
}

void produit_liberer(t_produit* le_produit) {
    if (le_produit == NULL) {
        fprintf(stderr, "Liberation d'un produit NULL.\n");
        exit(EXIT_FAILURE);
    }
    free(le_produit);
}
