#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "../include/commande.h"

t_commande* nouvelle_commande(int le_client, t_produit* le_produit) {
    t_commande* res = malloc(sizeof(t_commande));
    res->le_client = le_client;
    res->le_produit = le_produit;
    res->en_rupture = 0;
    return res;
}

void liberer_commande(t_commande** la_commande) {
    // On ne free pas le produit car il peut être utilisé plusieurs fois en meme temps par d'autres commandes
    free(*la_commande);
    *la_commande = NULL;
}
