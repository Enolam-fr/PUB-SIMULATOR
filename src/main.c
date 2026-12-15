#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#include "../include/gestionClient.h"
#include "../include/client.h"
#include "../include/pub.h"



int main(int argc, char** argv) {
    if(argc >= 2 && strcmp(argv[1], "pub") == 0) {
        unsigned int mon_port = 80;
        t_pub* mon_pub = nouveau_pub(mon_port, 10);
        ouvrir_pub(mon_pub);
    } else {
        lancer_nouveau_client();
    }
    return EXIT_SUCCESS;
}
