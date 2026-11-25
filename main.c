#include <stdio.h>
#include <stdlib.h>

#include "client.h"

int main() {
    t_client* client_test = nouveau_client();
    initier_connexion(client_test);
    quitter_pub(client_test);
    detruire_client(&client_test);
    return EXIT_SUCCESS;
}
