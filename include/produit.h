#ifndef PRODUIT_H
#define PRODUIT_H

typedef struct s_produit {
    unsigned int id;
    const char* nom;
    const char* recette;
    unsigned int temps_prepa;
    int quantite;
} t_produit;

t_produit* produit_nouveau (unsigned int id, const char* nom, const char* recette, unsigned int temps_de_prepa);

void produit_liberer(t_produit* le_produit);

#endif