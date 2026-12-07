#ifndef MOTEUR_H
#define MOTEUR_H

#include "commande.h"
typedef enum {
    ROBOT_PRET,
    ROBOT_EN_MOUVEMENT,
    ROBOT_ARRET_URGENCE
} EtatRobot;

EtatRobot obtenirEtatRobot(void);

void executerCommande(Commande c);
void arreterMoteurs(void);
void definirEtatRobot(EtatRobot nouvelEtat);

#endif
