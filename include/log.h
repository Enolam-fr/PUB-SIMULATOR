#ifndef LOG_H
#define LOG_H

/* Ajoute la ligne "id : message detail" à la fin du fichier nom_fichier (ex : "logs/pub.log"). detail peut être "". */
void ecrire_log(const char* nom_fichier, int id, const char* message, const char* detail);

#endif
