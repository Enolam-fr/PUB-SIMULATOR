#ifndef GESTION_CLIENT_H
#define GESTION_CLIENT_H

/**
 * Lance un programme de gestion de client qui :
 * instancie un client ;
 * le connecte au pub ;
 * permet à l'utilisateur de le controler via l'entrée standard ;
 * libère toutes les ressources allouées à la fin du programme ;
 * @return /
 */
void lancer_nouveau_client();

#endif