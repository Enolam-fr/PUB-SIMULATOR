#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#include "gestionClient.h"
#include "client.h"
#include "pub.h"



int main() {
    unsigned int mon_port = 80;
    t_client* client_test = nouveau_client();
    initier_connexion(client_test);
    t_pub* mon_pub = nouveau_pub(mon_port);
    ouvrir_pub(mon_pub);
    quitter_pub(client_test);
    detruire_client(&client_test);
    return EXIT_SUCCESS;
}
