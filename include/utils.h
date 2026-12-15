#ifndef UTILS_H
#define UTILS_H

/**
 * Decoupe un message serveur en plusieurs chaines de caractères selon un separateur. Renvoie la liste des sous-messsages obtenus.
 * @param response_serveur le message serveur à découper
 * @param nb_lus la taille du message à découper en tenant compt du '\0'
 * @param separateur le separateur selon lequel découper le message
 * @return une liste de chaines de caractères séparées correctement et se terminant par NULL
 * @warning utilisation de malloc : il faut libérer chacune des chaines de caractères renvoyées ainsi que le pointeur vers ces chaines 
 */
char** decouper_msg_serveur(char* response_serveur, int nb_lus, char separateur);

int commence_par(const char *msg, const char *debut);

#endif