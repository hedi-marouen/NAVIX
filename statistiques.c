#include <stdio.h>
#include "statistiques.h"

static int commandesNormales = 0;
static int commandesUrgentes = 0;
static int obstaclesDetectes = 0;
static int contournements = 0;
static int reculs = 0;

void initialiserStatistiques(void)
{
    commandesNormales = 0;
    commandesUrgentes = 0;
    obstaclesDetectes = 0;
    contournements = 0;
    reculs = 0;
}

void compterCommande(Commande c)
{
    if (c.priorite == URGENTE)
        commandesUrgentes++;
    else
        commandesNormales++;

    if (c.type == RECULER)
        compterRecul();
}

void compterObstacle(void)
{
    obstaclesDetectes++;
}

void compterContournement(void)
{
    contournements++;
}

void compterRecul(void)
{
    reculs++;
}

void afficherStatistiques(void)
{
    printf("\n========== RAPPORT STATISTIQUE ==========\n");
    printf("Commandes normales executees : %d\n", commandesNormales);
    printf("Commandes urgentes executees : %d\n", commandesUrgentes);
    printf("Obstacles detectes           : %d\n", obstaclesDetectes);
    printf("Contournements effectues     : %d\n", contournements);
    printf("Reculs effectues             : %d\n", reculs);
    printf("=========================================\n");
}
