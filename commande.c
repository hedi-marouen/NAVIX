
#include <stdio.h>
#include "commande.h"

void afficherCommande(Commande c)
{
    switch (c.type)
    {
        case AVANCER:
            printf("Commande : AVANCER\n");
            break;

        case RECULER:
            printf("Commande : RECULER\n");
            break;

        case TOURNER_GAUCHE:
            printf("Commande : TOURNER A GAUCHE\n");
            break;

        case TOURNER_DROITE:
            printf("Commande : TOURNER A DROITE\n");
            break;

        case ARRET_URGENCE:
            printf("Commande : ARRET D'URGENCE\n");
            break;
    }

    printf("Duree : %d secondes\n", c.duree);
    printf("Vitesse : %d\n", c.vitesse);
}
