#include "atelier.h"

#include <limits.h>
#include <stdint.h>
#include <stdlib.h>

/* FOURNIE - fonction complete, a conserver. */
Atelier *atelier_initialiser(void)
{
    Atelier *atelier = malloc(sizeof *atelier);
    if (atelier != NULL) {
        atelier_reinitialiser(atelier);
    }
    return atelier;
}

void atelier_reinitialiser(Atelier *atelier)
{
    /* TODO - MEMBRE B : atelier_reinitialiser.
       Retirer l'instruction provisoire et respecter le contrat de l'enonce. */
    atelier->commandes=NULL;
    atelier->nb_commandes=0;
    atelier->capacite=0;
    atelier->simulation_valide=0;
}

int atelier_rechercher(const Atelier *atelier, int id)
{
    /* TODO - MEMBRE B : atelier_rechercher.
       Retirer les instructions provisoires et respecter le contrat de l'enonce. */
    if (atelier == NULL || atelier->commandes == NULL) {
        return -1;
    }
    for (int i = 0; i < atelier->nb_commandes; i++) {
        if (id == atelier->commandes[i]->id) {
            return i;
        }
    }

}

int atelier_agrandir(Atelier *atelier)
{
    /* TODO - MEMBRE B : atelier_agrandir.
       Retirer les instructions provisoires et respecter le contrat de l'enonce. */
    if (atelier->nb_commandes < atelier->capacite) {
        return 1;
    }
    else if (atelier->capacite == 0){
        Commande **tmp = malloc(4* sizeof(*tmp));
        if (tmp == NULL) {   // tmp = Commande array, *tmp = 1 commande, **tmp = what's in commande
            return 0;
        }
        atelier->capacite =4;
        atelier->commandes = tmp;
        return 1;
    }
    else {
        Commande **tmp = realloc(atelier->commandes, (atelier->capacite * 2) * sizeof(*tmp) ); // atelier->commande = array
        if (tmp == NULL) {   // tmp = Commande array, *tmp = 1 commande, **tmp = what's in commande
            return 0;
        }
        atelier->commandes = tmp;
        atelier->capacite *= 2;
        return 1;
    }

}

int atelier_ajouter(Atelier *atelier, const Commande *commande){
    /* TODO - MEMBRE B : atelier_ajouter.
       Retirer les instructions provisoires et respecter le contrat de l'enonce. */
    if (atelier == NULL || !commande_est_valide(commande)) {
        return 0;
    }
    if (atelier_rechercher(atelier, commande->id) != -1) {
        return 0;                       /* id déjà utilisé */
    }
    if (!atelier_agrandir(atelier)) {
        return 0;
    }

    atelier->commandes[atelier->nb_commandes] = (Commande *)commande;
    atelier->nb_commandes++;
    atelier->simulation_valide = 0;
    return 1;
}

int atelier_supprimer(Atelier *atelier, int id)
{
    if (atelier == NULL)
    {
        return 0;
    }

    int indice = atelier_rechercher(atelier, id);

    if (indice == -1)
    {
        return 0;
    }

    commande_liberer(atelier->commandes[indice]);

    for (int i = indice; i < atelier->nb_commandes - 1; i++)
    {
        atelier->commandes[i] = atelier->commandes[i + 1];
    }

    atelier->nb_commandes--;
    atelier->commandes[atelier->nb_commandes] = NULL;
    atelier->simulation_valide = 0;

    return 1;
}

int atelier_modifier_priorite(Atelier *atelier, int id, int nouvelle_priorite)
{
    /* DONE - MEMBRE C : atelier_modifier_priorite.*/
    if (atelier == NULL || nouvelle_priorite < 1 || nouvelle_priorite > 3)
    {
        return 0;
    }

    int indice = atelier_rechercher(atelier, id);

    if (indice == -1)
    {
        return 0;
    }

    atelier->commandes[indice]->priorite = nouvelle_priorite;

    atelier->simulation_valide = 0;

    return 1;
}

void atelier_liberer(Atelier *atelier)
{
    /* DONE - MEMBRE C : atelier_liberer. */
    if (atelier == NULL)
    {
        return;
    }

    for (int i = 0; i < atelier->nb_commandes; i++)
    {
        commande_liberer(atelier->commandes[i]);
    }

    free(atelier->commandes);

    free(atelier);
}
