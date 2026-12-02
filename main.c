#include <stdio.h>
#include <stdlib.h>

#include "client.h"
#include "pub.h"

int main() {
    unsigned int mon_port = 80;
    t_pub* mon_pub = nouveau_pub(mon_port);
    t_client* client_test = nouveau_client();
    initier_connexion(client_test);
    quitter_pub(client_test);
    detruire_client(&client_test);
    return EXIT_SUCCESS;
}
