#include "gestionnaire.h"

void initialiserGestionnaire(Gestionnaire *g)
{
    initialiserFile(&g->fileNormale);
    initialiserFile(&g->fileUrgente);
}

int ajouter_commande_normale(Gestionnaire *g, Commande c)
{
    c.priorite = NORMALE;
    return enfiler(&g->fileNormale, c);
}

int ajouter_commande_urgente(Gestionnaire *g, Commande c)
{
    c.priorite = URGENTE;
    return enfiler(&g->fileUrgente, c);
}

int prendre_prochaine_commande(Gestionnaire *g, Commande *c)
{
    if (!fileEstVide(&g->fileUrgente))
        return defiler(&g->fileUrgente, c);

    if (!fileEstVide(&g->fileNormale))
        return defiler(&g->fileNormale, c);

    return 0;
}
