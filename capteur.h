#ifndef CAPTEUR_H
#define CAPTEUR_H

#define DISTANCE_SECURITE 20

int mesurerDistanceCm(const char *direction);
int detecterObstacle(int distance);
int simulerDetectionAleatoire(void);

#endif
