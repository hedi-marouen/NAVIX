#include "interface.h"
#include <stdio.h>
#include "moteur.h"
#include "simulation.h"

static EtatRobot etatRobot = ROBOT_PRET;

EtatRobot obtenirEtatRobot(void)
{
    return etatRobot;
}

void arreterMoteurs(void)
{
    etatRobot = ROBOT_ARRET_URGENCE;

    printf("\n!!! MOTEURS ARRETES !!!\n");
}

void executerCommande(Commande c)
{
    switch (c.type)
    {
        case AVANCER:
            etatRobot = ROBOT_EN_MOUVEMENT;
            couleur(VERT);
            printf("Robot : AVANCER\n");
            couleur(BLANC);
            break;

        case RECULER:
            etatRobot = ROBOT_EN_MOUVEMENT;
            couleur(JAUNE);
            printf("Robot : RECULER\n");
            couleur(BLANC);
            break;

        case TOURNER_GAUCHE:
            etatRobot = ROBOT_EN_MOUVEMENT;
            couleur(CYAN);
            printf("Robot : TOURNER A GAUCHE\n");
            couleur(BLANC);
            break;

        case TOURNER_DROITE:
            etatRobot = ROBOT_EN_MOUVEMENT;
            couleur(VERT);
            printf("Robot : TOURNER A DROITE\n");
            couleur(BLANC);
            break;

        case ARRET_URGENCE:
            arreterMoteurs();
            return;

        default:
            printf("Commande inconnue.\n");
            return;
    }

    printf("Vitesse : %d\n", c.vitesse);
    printf("Duree : %d secondes\n", c.duree);
}
void definirEtatRobot(EtatRobot nouvelEtat)
{
    etatRobot = nouvelEtat;
}
