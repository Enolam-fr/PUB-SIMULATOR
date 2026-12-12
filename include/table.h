#ifndef TABLE_H
#define TABLE_H

#include "commande.h"

enum etat_table {
    LIBRE,
    OCCUPEE,
    COMPLETE,
};

typedef struct s_table {
    unsigned int id;
    unsigned int capacite_maximale;
    unsigned int nb_clients;
    int* clients;
    enum etat_table etat;
    t_commande** les_commandes_en_cours;
} t_table;

t_table* nouvelle_table(unsigned int id, unsigned int capacite_maximale);

void* recevoir_client(void* socket_client);

void appeler_serveur(t_table* la_table);

void recevoir_livraison(t_table* la_table, t_commande** la_livraison);

void liberer_table(t_table* la_table); // liberer de la mémoire

#endif