#include <stdlib.h>
#include <stdio.h>
#include <windows.h>
#include <string.h>
#include "interface.h"

void couleur(int c)
{
    SetConsoleTextAttribute(
        GetStdHandle(STD_OUTPUT_HANDLE), c
    );
}

void positionnerCurseur(int x, int y)
{
    COORD pos;
    pos.X = x;
    pos.Y = y;

    SetConsoleCursorPosition(
        GetStdHandle(STD_OUTPUT_HANDLE), pos
    );
}

void effacerEcran(void)
{
    system("cls");
}

void afficherLigne(char caractere, int longueur)
{
    int i;

    for (i = 0; i < longueur; i++)
        printf("%c", caractere);

    printf("\n");
}
    void afficherEntete(void)
{
    couleur(CYAN);

    printf("\n");

    afficherCentre("============================================================");
    afficherCentre("NAVIX");
    afficherCentre("SYSTEME INTELLIGENT DE NAVIGATION ROBOTIQUE");
    afficherCentre("============================================================");

    couleur(BLANC);
}

void afficherMenu(void)
{
    couleur(JAUNE);
    afficherCentre("NAVIX - MENU PRINCIPAL");

    couleur(CYAN);
    afficherCentre("================================================");

    couleur(BLEU);
    afficherCentre("[1]  Ajouter une commande normale");
    afficherCentre("[2]  Simulation aleatoire du capteur");
    afficherCentre("[3]  Navigation intelligente");
    afficherCentre("[4]  Executer les commandes");
    afficherCentre("[5]  Afficher les statistiques");

    couleur(ROUGE);
    afficherCentre("[0]  Quitter");

    couleur(CYAN);
    afficherCentre("================================================");

    couleur(VERT);
    afficherCentreSansRetour("Votre choix : ");

    couleur(BLANC);
}

void afficherEtatFiles(int normales, int urgentes)
{
    char ligne[100];

    couleur(CYAN);
    afficherCentre("========== ETAT DES COMMANDES ==========");

    sprintf(ligne, "Commandes normales : %d", normales);
    couleur(BLEU);
    afficherCentre(ligne);

    sprintf(ligne, "Commandes urgentes : %d", urgentes);
    couleur(ROUGE);
    afficherCentre(ligne);

    sprintf(ligne, "Total en attente : %d", normales + urgentes);
    couleur(VERT);
    afficherCentre(ligne);

    couleur(CYAN);
    afficherCentre("=========================================");

    couleur(BLANC);
}
void afficherEtatRobot(EtatRobot etat)
{
    couleur(CYAN);
    afficherCentre("========== ETAT DU ROBOT ==========");

    switch (etat)
    {
        case ROBOT_PRET:
            couleur(VERT);
            afficherCentre("[OK] ROBOT PRET");
            break;

        case ROBOT_EN_MOUVEMENT:
            couleur(BLEU);
            afficherCentre("[>>] ROBOT EN MOUVEMENT");
            break;

        case ROBOT_ARRET_URGENCE:
            couleur(ROUGE);
            afficherCentre("[!!] ARRET D'URGENCE");
            break;
    }

    couleur(BLANC);
}
void afficherNotification(int type, const char *message)
{
    switch (type)
    {
        case 1:
            couleur(VERT);
            printf("\n[ SUCCES ] %s\n", message);
            break;

        case 2:
            couleur(JAUNE);
            printf("\n[ ATTENTION ] %s\n", message);
            break;

        case 3:
            couleur(ROUGE);
            printf("\n[ ERREUR ] %s\n", message);
            break;

        default:
            couleur(CYAN);
            printf("\n[ INFO ] %s\n", message);
            break;
    }

    couleur(BLANC);
}
void afficherCentre(const char *texte)
{
    CONSOLE_SCREEN_BUFFER_INFO info;
    int largeur;
    int longueur;
    int espaces;
    int i;

    GetConsoleScreenBufferInfo(
        GetStdHandle(STD_OUTPUT_HANDLE), &info
    );

    largeur = info.srWindow.Right - info.srWindow.Left + 1;
    longueur = (int)strlen(texte);

    espaces = (largeur - longueur) / 2;

    if (espaces < 0)
        espaces = 0;

    for (i = 0; i < espaces; i++)
        printf(" ");

    printf("%s\n", texte);
}
void afficherCentreSansRetour(const char *texte)
{
    CONSOLE_SCREEN_BUFFER_INFO info;
    int largeur;
    int longueur;
    int espaces;
    int i;

    GetConsoleScreenBufferInfo(
        GetStdHandle(STD_OUTPUT_HANDLE), &info
    );

    largeur = info.srWindow.Right - info.srWindow.Left + 1;
    longueur = (int)strlen(texte);
    espaces = (largeur - longueur) / 2;

    if (espaces < 0)
        espaces = 0;

    for (i = 0; i < espaces; i++)
        printf(" ");

    printf("%s", texte);
    fflush(stdout);
}


