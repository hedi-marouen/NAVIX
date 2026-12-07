
#include <stdio.h>
#include <time.h>
#include "journal.h"

void enregistrerEvenement(const char *message)
{
    FILE *fichier = fopen("journal_robot.txt", "a");

    if (fichier == NULL)
    {
        printf("Erreur lors de l'ouverture du journal.\n");
        return;
    }

    time_t maintenant = time(NULL);
    struct tm *date = localtime(&maintenant);

    if (date != NULL)
    {
        fprintf(fichier,
                "[%02d/%02d/%04d %02d:%02d:%02d] [SYSTEME] %s\n",
                date->tm_mday,
                date->tm_mon + 1,
                date->tm_year + 1900,
                date->tm_hour,
                date->tm_min,
                date->tm_sec,
                message);
    }

    fclose(fichier);
}

void enregistrerCommande(Commande c)
{
    FILE *fichier = fopen("journal_robot.txt", "a");

    if (fichier == NULL)
    {
        printf("Erreur lors de l'ouverture du journal.\n");
        return;
    }

    time_t maintenant = time(NULL);
    struct tm *date = localtime(&maintenant);

    char nomCommande[40];

    switch (c.type)
    {
        case AVANCER:
            snprintf(nomCommande, sizeof(nomCommande), "AVANCER");
            break;

        case RECULER:
            snprintf(nomCommande, sizeof(nomCommande), "RECULER");
            break;

        case TOURNER_GAUCHE:
            snprintf(nomCommande, sizeof(nomCommande), "TOURNER GAUCHE");
            break;

        case TOURNER_DROITE:
            snprintf(nomCommande, sizeof(nomCommande), "TOURNER DROITE");
            break;

        case ARRET_URGENCE:
            snprintf(nomCommande, sizeof(nomCommande), "ARRET URGENCE");
            break;

        default:
            snprintf(nomCommande, sizeof(nomCommande), "INCONNUE");
            break;
    }

    if (date != NULL)
    {
        fprintf(fichier,
                "[%02d/%02d/%04d %02d:%02d:%02d] [%s] Commande : %s\n",
                date->tm_mday,
                date->tm_mon + 1,
                date->tm_year + 1900,
                date->tm_hour,
                date->tm_min,
                date->tm_sec,
                c.priorite == URGENTE ? "URGENT" : "NORMALE",
                nomCommande);
    }

    fclose(fichier);
}
