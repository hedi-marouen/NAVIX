#ifndef STATISTIQUES_H
#define STATISTIQUES_H

#include "commande.h"

void initialiserStatistiques(void);
void compterCommande(Commande c);
void compterObstacle(void);
void compterContournement(void);
void compterRecul(void);
void afficherStatistiques(void);


#endif
