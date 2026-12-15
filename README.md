# Projet PUB-SIMULATOR

## Introduction

Un pub accueille des clients qui s'installent à des tables afin de consommer des produits proposés par
l'établissement. L’établissement est un service rendu par un programme qui tourne en permanence
sur une machine dédiée. Les programmes clients communiquent avec le pub à travers le réseau

## Objectif

**Réaliser une simulation d'un pub dans lequel plusieurs clients interagissent avec le personnel de l'établissement.**


## Architecture du Projet

PUB-SIMULATOR/

├── README.md


build/
    ├── barman.o
    
    ├── client.o

    ├── commande.o

    ├── produit.o

    ├── pub.o

    ├── serveur.o

    ├── table.o

include/
    ├── barman.h

    ├── client.h

    ├── commande.h

    ├── produit.h

    ├── pub.h

    ├── serveur.h

    ├── table.h
src/
    ├──client.c

    ├──main.c

├── Makefile









## Fonctionnement

### Protocole de communication

Il existe un protocole de communication entre pub et client et entre client et pub connu par ces deux types dans le code et décrit ci-dessous :

De Client à Pub :

- un client peut demander les tables disponibles avec "REQUEST_TABLES_LIBRES"
- un client peut demander les boissons disponibles avec "REQUEST_BOISSONS_DISPO"
- un client peut demander à s'installer à une table avec "REQUEST_INSTALLATION:&lt;nom de la table&gt;"
- un client peut commander une boisson avec "REQUEST_COMMANDE:&lt;boisson choisie&gt;"
- un client peut appeler un serveur pour toute une table avec "REQUEST_SERVEUR"
- un client peut envoyer un message dans le groupe de discussion de la table avec "MESSAGE:&lt;message envoyé par le client&gt;"
- un client peut quitter la table où il se trouve dans le pub avec "REQUEST_QUITTER_TABLE"

De Pub à Client :

- le pub peut envoyer un simple message à client sans aucun contexte, celui-ci sera affiché tel quel
- le pub peut envoyer un message provenant du salon de discussion de la table d'un client à ce client avec "MESSAGE:&lt;message envoyé dans le salon&gt;"
- le pub peut servir un client ayant commandé avec "LIVRAISON:&lt;commande envoyée&gt;"
- le pub peut lister toutes les tables libres à client avec "TABLES_LIBRES:&lt;table 1&gt;;&lt;table 2&gt;;&lt;...&gt;;&lt;table n&gt;"
- le pub peut lister toutes les boissons disponibles à lient avec "BOISSONS:&lt;boisson 1&gt;;&lt;boisson 2&gt;;&lt;...&gt;;&lt;boisson n&gt;"
- le pub peut envoyer la reponse d'un serveur après qu'un client l'ait appelé à ce même client avec "REPONSE_SERVEUR:&lt;la reponse&gt;", cette réponse varie en fonction de l'état du serveur
- le pub peut envoyer la confirmation de réception d'une commande par la table en attendant qu'un serveur vienne la chercher avec "REPONSE_COMMANDE:&lt;la reponse&gt;"
- le pub peut envoyer la confirmation de l'installation d'un client à ce même client avec "INSTALLATION:&lt;la reponse&gt;"






## Auteurs

Projet réalisé par **SERHANI Samir**, **OWONA Malone**, **RANSON Antoine** et **GRIBOUX Louis**