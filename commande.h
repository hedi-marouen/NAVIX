#ifndef COMMANDE_H
#define COMMANDE_H

typedef enum {
    AVANCER,
    RECULER,
    TOURNER_GAUCHE,
    TOURNER_DROITE,
    ARRET_URGENCE
} TypeCommande;

typedef enum {
    NORMALE,
    URGENTE
} Priorite;

typedef struct {
    TypeCommande type;
    int duree;
    int vitesse;
    Priorite priorite;
} Commande;
void afficherCommande(Commande c);

#endif
