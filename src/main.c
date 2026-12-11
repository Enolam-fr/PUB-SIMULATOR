#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#include "../include/gestionClient.h"
#include "../include/client.h"
#include "../include/pub.h"



int main() {
    // Soit pub soit client ici j'ai choisi client (à l'avenir il faudra faire un if / else)

    // unsigned int mon_port = 80;
    // t_client* client_test = nouveau_client();
    // initier_connexion(client_test);
    // t_pub* mon_pub = nouveau_pub(mon_port);
    // ouvrir_pub(mon_pub);
    // quitter_pub(client_test);
    // detruire_client(&client_test);

    lancer_nouveau_client();
    return EXIT_SUCCESS;
}
