#include <stdio.h>
#include "capteur.h"
#include "stdlib.h"

int mesurerDistanceCm(const char *direction)
{
    int distance;

    printf("Distance %s (cm) : ", direction);
    scanf("%d", &distance);

    return distance;
}

int detecterObstacle(int distance)
{
    if (distance <= DISTANCE_SECURITE)
        return 1;

    return 0;
}
int simulerDetectionAleatoire(void)
{
    return rand() % 2;
}
