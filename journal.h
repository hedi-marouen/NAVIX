#ifndef JOURNAL_H
#define JOURNAL_H

#include "commande.h"

void enregistrerEvenement(const char *message);
void enregistrerCommande(Commande c);

#endif
