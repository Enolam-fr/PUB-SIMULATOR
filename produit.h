#ifndef PRODUIT_H
#define PRODUIT_H

typedef struct s_produit {
    unsigned int id;
    char* nom;
    char* recette;
    unsigned int temps_de_preparation;
} t_produit;

t_produit* nouveau_produit(unsigned int id, char* nom, char* recette, unsigned int* temps_de_preparation);

void liberer_produit(t_produit* le_produit);

#endif