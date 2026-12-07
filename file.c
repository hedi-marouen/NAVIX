
#include <stdio.h>
#include <stdlib.h>
#include "file.h"

/* Initialiser la file */
void initialiserFile(File *f)
{
    f->debut = NULL;
    f->fin = NULL;
    f->nombre = 0;
}

/* Verifier si la file est vide */
int fileEstVide(File *f)
{
    return f->debut == NULL;
}

/* Ajouter une commande a la fin */
int enfiler(File *f, Commande c)
{
    Noeud *nouveau = malloc(sizeof(Noeud));

    if (nouveau == NULL)
    {
        printf("Erreur d'allocation memoire.\n");
        return 0;
    }

    nouveau->commande = c;
    nouveau->suivant = NULL;

    if (fileEstVide(f))
    {
        f->debut = nouveau;
        f->fin = nouveau;
    }
    else
    {
        f->fin->suivant = nouveau;
        f->fin = nouveau;
    }

    f->nombre++;

    return 1;
}

/* Retirer la premiere commande */
int defiler(File *f, Commande *c)
{
    if (fileEstVide(f))
        return 0;

    Noeud *temp = f->debut;

    *c = temp->commande;

    f->debut = f->debut->suivant;

    if (f->debut == NULL)
        f->fin = NULL;

    free(temp);

    f->nombre--;

    return 1;
}

