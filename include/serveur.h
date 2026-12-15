#ifndef SERVEUR_H
#define SERVEUR_H
#include <pthread.h>
#include "table.h"
#include "commande.h"


enum status_serveur{    // Permet de stocker plusieurs états pour les commandes
    DISPONIBLE,
    COMMANDE_PRISE,
    TRANSMISSION,
    LIVRAISON,
};


typedef struct s_serveur {
    unsigned int id; 
    int nb_commandes;
    int nb_pretes;
    enum status_serveur etat;
    unsigned int delai_deplacement_serveur;
    t_table* la_table;
    t_commande** les_commandes;
    struct s_pub* le_pub;
    pthread_cond_t condition_pretes;
    pthread_t thread;
} t_serveur;


/**
 *  Permet d'instancier un nouveau serveur en mémoire
 * @param id l'id du serveur
 * @param le_pub un pointeur vers le pub dans lequel le serveur travaille
 * @return renvoie un pointeur vers le nouveau serveur
 */

t_serveur* serveur_nouveau(unsigned int id, struct s_pub* le_pub);




/**
 * Ajoute la table dans la file des appels du pub et réveille un serveur disponible
 * @param le_pub le pub contenant la file des appels
 * @param la_table la table qui va faire appelle à un serveur
 * @return /
 * @warning Verifier que le mutex du pub soit verrouillé avant tout appel
 */


    
void serveur_appeler(struct s_pub* le_pub, t_table* la_table);

/** 
 * Le serveur récupère les commandes de la table si tous les clients ont commandé
 * @param le_serveur le serveur qui prend les commandes
 * @param la_table la table à qui ont prend les commandes
 * @return 0 si les commandes ont été bien prises en compte, 1 sinon
 * @warning Vérifier que le mutex du pub soit verrouillé avant tout appel
 */

int serveur_prendre_commandes(t_serveur* le_serveur, t_table* la_table);


/**
 * Libère le serveur passé en paramètre de la mémoire avec que ses commandes
 * @param le_serveur le serveur à libérer
 * @return /
 */
void  serveur_liberer(t_serveur* le_serveur);



/**
 * Le serveur transmet ses commandes au barman tout en les ajoutant dans la file du barman
 * @param le_serveur le serveur qui envoie ses commandes
 * @return /
 * @warning Vérifier que le mutex du pub soit verrouillé avant tout appel
 */
void serveur_transmettre_commandes(t_serveur* le_serveur);

/**
 * Le serveur sert ses commandes prêtes à la table associée puis redevient disponible
 * @param le_serveur le serveur sert ses commandes
 * @return /
 * @warning Vérifier que le mutex du pub soit verrouillé avant tout appel
 */
void serveur_livrer_commandes(t_serveur* le_serveur);

/**
 *  La Boucle de travail d'un serveur : attend un appel d'une table, prend les commandes de cette derniere, les envoies au barman puis les sert.
 *
 * Fonction a utiliser avec un thread
 *
 * @param le_serveur pointeur vers le serveur (t_serveur*)
 * @return NULL en fin de thread.
 */
void* serveur_travailler(void* le_serveur);



/**
 * 
 */
void serveur_attendre_commandes(t_serveur* le_serveur);

/**
 * Le serveur passe à la table et demande aux clients qui ne commandent plus s'ils veulent autre chose.
 * À appeler avec le mutex du pub verrouillé.
 * @param le_serveur le serveur qui passe
 * @param la_table la table visitée
 */
void serveur_passer_table(t_serveur* le_serveur, t_table* la_table);

#endif