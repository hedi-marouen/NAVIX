#ifndef GESTIONNAIRE_H
#define GESTIONNAIRE_H

#include "file.h"

typedef struct {
    File fileNormale;
    File fileUrgente;
} Gestionnaire;

void initialiserGestionnaire(Gestionnaire *g);

int ajouter_commande_normale(Gestionnaire *g, Commande c);

int ajouter_commande_urgente(Gestionnaire *g, Commande c);

int prendre_prochaine_commande(Gestionnaire *g, Commande *c);

#endif
