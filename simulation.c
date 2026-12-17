#include "simulation.h"
#include <limits.h>
#include <stddef.h>

/* FOURNIE - fonction complete, a conserver. */
static int precede(const Commande *candidate, const Commande *meilleure)
{
    if (candidate->priorite != meilleure->priorite) {
        return candidate->priorite < meilleure->priorite;
    }
    if (candidate->arrivee != meilleure->arrivee) {
        return candidate->arrivee < meilleure->arrivee;
    }
    return candidate->id < meilleure->id;
}

/* FOURNIE - fonction complete, a conserver. */
static void reinitialiser_resultats(Atelier *atelier)
{
    int i;
    atelier->simulation_valide = 0;
    for (i = 0; i < atelier->nb_commandes; ++i) {
        atelier->commandes[i]->debut = -1;
        atelier->commandes[i]->fin = -1;
    }
}

int simulation_selectionner_commande(const Atelier *atelier, int instant)
{
    if (atelier == NULL)
    {
        return -1;
    }

    int meilleur = -1;

    for (int i = 0; i < atelier->nb_commandes; i++)
    {
        const Commande *commande = atelier->commandes[i];

        if (commande->arrivee <= instant && commande->debut == -1)
        {
            // nouvelle version avec le code forunis du prof (precede)
            /*if (meilleur == -1)
            {
                meilleur = i;
            }
            else
            {
                const Commande *choisie = atelier->commandes[meilleur];

                if (commande->priorite < choisie->priorite)
                {
                    meilleur = i;
                }
                else if (commande->priorite == choisie->priorite)
                {
                    if (commande->arrivee < choisie->arrivee)
                    {
                        meilleur = i;
                    }
                    else if (commande->arrivee == choisie->arrivee)
                    {
                        if (commande->id < choisie->id)
                        {
                            meilleur = i;
                        }
                    }
                }
            }*/
            if (meilleur == -1 || precede(commande, atelier->commandes[meilleur]))
            {
                meilleur = i;
            }
        }
    }

    return meilleur;
}

int simulation_prochaine_arrivee(const Atelier *atelier)
{
    int prochaine = -1;

    if (atelier == NULL) {
        return -1;
    }
    for (int i = 0; i < atelier->nb_commandes; i++) {
        const Commande *c = atelier->commandes[i];
        if (c->debut == -1 && (prochaine == -1 || c->arrivee < prochaine)) {
            prochaine = c->arrivee;
        }
    }
    return prochaine;
}

int simulation_executer(Atelier *atelier)
{
    if (atelier == NULL || atelier->nb_commandes == 0) {
        return 0;
    }

    reinitialiser_resultats(atelier);

    int instant = 0;
    int nb_traitees = 0;

    while (nb_traitees < atelier->nb_commandes) {
        int indice = simulation_selectionner_commande(atelier, instant);

        if (indice == -1) {
            int prochaine = simulation_prochaine_arrivee(atelier);
            if (prochaine == -1) {          /* ne devrait pas arriver */
                reinitialiser_resultats(atelier);
                return 0;
            }
            instant = prochaine;
        } else {
            Commande *commande = atelier->commandes[indice];

            if (commande->duree > INT_MAX - instant) {   /* fin > INT_MAX */
                reinitialiser_resultats(atelier);
                return 0;
            }
            commande->debut = instant;
            commande->fin = instant + commande->duree;
            instant = commande->fin;
            nb_traitees++;
        }
    }

    atelier->simulation_valide = 1;
    return 1;
}

double simulation_attente_moyenne(const Atelier *atelier)
{
    /* DONE - MEMBRE C : simulation_attente_moyenne.*/
    if (atelier == NULL || atelier->simulation_valide == 0)
    {
        return -1.0;
    }

    if (atelier->nb_commandes == 0)
    {
        return -1.0;
    }

    double attente_totale = 0.0;

    for (int i = 0; i < atelier->nb_commandes; i++)
    {
        attente_totale += atelier->commandes[i]->debut
                         - atelier->commandes[i]->arrivee;
    }

    return attente_totale / atelier->nb_commandes;
}

/* FOURNIE - fonction complete, a conserver. */
int simulation_duree_totale(const Atelier *atelier)
{
    int derniere_fin = 0;
    int i;
    if (atelier == NULL || !atelier->simulation_valide ||
        atelier->nb_commandes == 0) {
        return -1;
    }
    for (i = 0; i < atelier->nb_commandes; ++i) {
        if (atelier->commandes[i]->fin > derniere_fin) {
            derniere_fin = atelier->commandes[i]->fin;
        }
    }
    return derniere_fin;
}
