
#ifndef FILE_H
#define FILE_H

#include <stddef.h>
#include "commande.h"

/* Un element de la liste chainee */
typedef struct Noeud {
    Commande commande;
    struct Noeud *suivant;
} Noeud;

/* Structure de la file */
typedef struct {
    Noeud *debut;
    Noeud *fin;
    int nombre;
} File;

void initialiserFile(File *f);
int enfiler(File *f, Commande c);
int defiler(File *f, Commande *c);
int fileEstVide(File *f);

#endif

