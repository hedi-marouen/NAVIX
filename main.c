#include "interface.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "commande.h"
#include "gestionnaire.h"
#include "moteur.h"
#include "capteur.h"
#include "journal.h"
#include "statistiques.h"
/* Saisir une commande normale */
void saisirCommande(Gestionnaire *robot)
{
    Commande c;
    int choix;

    printf("\n===== NOUVELLE COMMANDE =====\n");
    printf("1. AVANCER\n");
    printf("2. RECULER\n");
    printf("3. TOURNER A GAUCHE\n");
    printf("4. TOURNER A DROITE\n");
    printf("Votre choix : ");

    if (scanf("%d", &choix) != 1)
    {
        afficherNotification(3, "Saisie invalide.");
        return;
    }

    switch (choix)
    {
        case 1: c.type = AVANCER; break;
        case 2: c.type = RECULER; break;
        case 3: c.type = TOURNER_GAUCHE; break;
        case 4: c.type = TOURNER_DROITE; break;

        default:
            afficherNotification(3, "Commande inconnue.");
            return;
    }

    printf("Duree en secondes : ");

    if (scanf("%d", &c.duree) != 1 || c.duree <= 0)
    {
        printf("Duree invalide.\n");
        return;
    }

    printf("Vitesse (0 a 100) : ");

    if (scanf("%d", &c.vitesse) != 1 ||
        c.vitesse < 0 || c.vitesse > 100)
    {
        printf("Vitesse invalide.\n");
        return;
    }

    if (ajouter_commande_normale(robot, c))
    {
        afficherNotification(1, "Commande ajoutee avec succes.");
        enregistrerEvenement("Commande normale ajoutee.");
    }
    else
    {
        printf("Impossible d'ajouter la commande (memoire insuffisante).\n");
    }
}

/* Simuler le capteur */
void simulerCapteur(Gestionnaire *robot)
{
    Commande c;
    int devant, droite, gauche, derriere;
    int choixDirection;

    /* Mesurer devant le robot */
    devant = mesurerDistanceCm("devant");

    printf("Distance devant : %d cm\n", devant);

    /* Detecter un obstacle */
    if (detecterObstacle(devant))
    {
        afficherNotification(2, "OBSTACLE DETECTE !");
        compterObstacle();

        /* Arret immediat */
        arreterMoteurs();

        /* Ajouter l'arret urgent */
        c.type = ARRET_URGENCE;
        c.duree = 0;
        c.vitesse = 0;

        if (!ajouter_commande_urgente(robot, c))
        {
            printf("Impossible d'ajouter l'arret urgent.\n");
            return;
        }

        enregistrerEvenement("Obstacle detecte : arret urgent.");

        /* Mesurer les deux directions */
        droite = mesurerDistanceCm("droite");
        gauche = mesurerDistanceCm("gauche");

        printf("\nDistance droite : %d cm\n", droite);
        printf("Distance gauche : %d cm\n", gauche);

        /* Les deux directions sont bloquees */
        if (droite <= DISTANCE_SECURITE &&
            gauche <= DISTANCE_SECURITE)
        {
            printf("\nLes deux directions sont bloquees.\n");

            derriere = mesurerDistanceCm("derriere");

            if (derriere > DISTANCE_SECURITE)
            {
                printf("Arriere libre : recul possible.\n");

                c.type = RECULER;
                c.duree = 1;
                c.vitesse = 30;

                if (!ajouter_commande_urgente(robot, c))
                {
                    printf("Impossible de planifier le recul.\n");
                    return;
                }

                enregistrerEvenement("Recul de degagement planifie.");
            }
            else
            {
                printf("Arriere bloque : robot maintenu a l'arret.\n");
                enregistrerEvenement("Obstacle dans toutes les directions.");
            }

            return;
        }

        /* Choisir la direction la plus degagee */
        if (droite > DISTANCE_SECURITE &&
            gauche > DISTANCE_SECURITE)
        {
            if (droite >= gauche)
                choixDirection = 1;
            else
                choixDirection = 2;
        }
        else if (droite > DISTANCE_SECURITE)
        {
            choixDirection = 1;
        }
        else
        {
            choixDirection = 2;
        }

        /* Planifier le contournement */
        if (choixDirection == 1)
        {
            printf("\nDirection choisie : DROITE\n");

            c.type = TOURNER_DROITE;
            c.duree = 1;
            c.vitesse = 50;

            if (!ajouter_commande_urgente(robot, c))
                return;

            c.type = AVANCER;
            c.duree = 2;
            c.vitesse = 50;

            if (!ajouter_commande_urgente(robot, c))
                return;

            c.type = TOURNER_GAUCHE;
            c.duree = 1;
            c.vitesse = 50;

            if (!ajouter_commande_urgente(robot, c))
                return;
        }
        else
        {
            printf("\nDirection choisie : GAUCHE\n");

            c.type = TOURNER_GAUCHE;
            c.duree = 1;
            c.vitesse = 50;

            if (!ajouter_commande_urgente(robot, c))
                return;

            c.type = AVANCER;
            c.duree = 2;
            c.vitesse = 50;

            if (!ajouter_commande_urgente(robot, c))
                return;

            c.type = TOURNER_DROITE;
            c.duree = 1;
            c.vitesse = 50;

            if (!ajouter_commande_urgente(robot, c))
                return;
        }

        printf("\nContournement planifie.\n");
        enregistrerEvenement("Contournement planifie.");
        compterContournement();
    }
    else
    {
        afficherNotification(1, "Voie libre. Aucun obstacle detecte.");
    }
}
void simulerCapteurAleatoire(Gestionnaire *robot)
{
    Commande c;
    int droite, gauche, derriere;

    printf("\n===== SIMULATION ALEATOIRE DU CAPTEUR =====\n");

    if (!simulerDetectionAleatoire())
    {
        afficherNotification(1, "Voie libre. Aucun obstacle detecte.");
        enregistrerEvenement("Simulation aleatoire : voie libre.");
        return;
    }

    afficherNotification(2, "OBSTACLE DETECTE !");
    compterObstacle();

    arreterMoteurs();

    /* Ajouter l'arret urgent */
    c.type = ARRET_URGENCE;
    c.duree = 0;
    c.vitesse = 0;

    if (!ajouter_commande_urgente(robot, c))
    {
        printf("Impossible d'ajouter l'arret urgent.\n");
        return;
    }

    enregistrerEvenement("Obstacle aleatoire detecte : arret urgent.");

    /* Mesurer les deux cotes */
    droite = mesurerDistanceCm("droite");
    gauche = mesurerDistanceCm("gauche");

    printf("Distance droite : %d cm\n", droite);
    printf("Distance gauche : %d cm\n", gauche);

    /* Les deux cotes sont bloques */
    if (droite <= DISTANCE_SECURITE &&
        gauche <= DISTANCE_SECURITE)
    {
        printf("Les deux cotes sont bloques.\n");

        derriere = mesurerDistanceCm("derriere");

        if (derriere > DISTANCE_SECURITE)
        {
            c.type = RECULER;
            c.duree = 1;
            c.vitesse = 30;

            ajouter_commande_urgente(robot, c);
            printf("Recul planifie.\n");
        }
        else
        {
            printf("Aucune direction libre. Robot a l'arret.\n");
        }

        return;
    }

    /* Choisir le cote le plus degage */
    if (droite > gauche && droite > DISTANCE_SECURITE)
    {
        printf("Direction choisie : DROITE\n");

        c.type = TOURNER_DROITE;
        c.duree = 1;
        c.vitesse = 50;
        ajouter_commande_urgente(robot, c);

        c.type = AVANCER;
        c.duree = 2;
        c.vitesse = 50;
        ajouter_commande_urgente(robot, c);

        c.type = TOURNER_GAUCHE;
        c.duree = 1;
        c.vitesse = 50;
        ajouter_commande_urgente(robot, c);
    }
    else
    {
        printf("Direction choisie : GAUCHE\n");

        c.type = TOURNER_GAUCHE;
        c.duree = 1;
        c.vitesse = 50;
        ajouter_commande_urgente(robot, c);

        c.type = AVANCER;
        c.duree = 2;
        c.vitesse = 50;
        ajouter_commande_urgente(robot, c);

        c.type = TOURNER_DROITE;
        c.duree = 1;
        c.vitesse = 50;
        ajouter_commande_urgente(robot, c);
    }

    enregistrerEvenement("Contournement planifie.");
    compterContournement();
}

/* Executer toutes les commandes en attente */
void executerToutesLesCommandes(Gestionnaire *robot)
{
    Commande resultat;

    printf("\n===== EXECUTION AUTOMATIQUE =====\n");

    while (prendre_prochaine_commande(robot, &resultat))
    {
        printf("\nCommande selectionnee :\n");

        afficherCommande(resultat);

        executerCommande(resultat);
        afficherEtatRobot(obtenirEtatRobot());
        compterCommande(resultat);
        enregistrerCommande(resultat);
    }
    definirEtatRobot(ROBOT_PRET);
    printf("\nToutes les commandes en attente ont ete traitees.\n");
}


int main(void)
{
    Gestionnaire robot;
    int choix;

    srand((unsigned int)time(NULL));

    initialiserGestionnaire(&robot);
    initialiserStatistiques();
    couleur(CYAN);
    printf("\nBienvenue dans NAVIX !\n");
    printf("Systeme intelligent de navigation robotique\n");
    couleur(BLANC);

Sleep(1500);

    do
    {
        effacerEcran();
        afficherEntete();
        afficherEtatRobot(obtenirEtatRobot());
        afficherEtatFiles(
           robot.fileNormale.nombre,
           robot.fileUrgente.nombre
);

afficherMenu();

        if (scanf("%d", &choix) != 1)
        {
            printf("\nSaisie invalide.\n");
            return 1;
        }

        switch (choix)
        {
            case 1:
                saisirCommande(&robot);
                break;

            case 2:
                simulerCapteurAleatoire(&robot);
                break;

            case 3:
                simulerCapteur(&robot);
                break;

            case 4:
                executerToutesLesCommandes(&robot);
                break;

            case 5:
                afficherStatistiques();
                break;

            case 0:
                printf("\nFermeture du systeme.\n");
                enregistrerEvenement("Arret du programme.");
                break;

            default:
                printf("\nChoix invalide.\n");
                break;
        }

        if (choix != 0)
        {
            printf("\nAppuyez sur Entree pour continuer...");
            getchar();
            getchar();
        }

    } while (choix != 0);

    return 0;
}
