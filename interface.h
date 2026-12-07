
#ifndef INTERFACE_H
#define INTERFACE_H

#include <windows.h>
#include "moteur.h"

/* Couleurs */
#define BLEU       11
#define VERT       10
#define JAUNE      14
#define ROUGE      12
#define BLANC      7
#define GRIS       8
#define CYAN       3

void couleur(int c);
void positionnerCurseur(int x, int y);
void effacerEcran(void);
void afficherEntete(void);
void afficherMenu(void);
void afficherLigne(char caractere, int longueur);
void afficherEtatFiles(int normales, int urgentes);
void afficherEtatRobot(EtatRobot etat);
void afficherNotification(int type, const char *message);
void afficherCentre(const char *texte);
void afficherCentreSansRetour(const char *texte);

#endif

