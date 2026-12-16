#include "commande.h"
#include <stdlib.h>
#include <string.h>

int commande_est_valide(const Commande *commande)
{
    const char *fin_description;
    int i;

    /* 1. Verif de l'existance de la commande. */
    if (commande == NULL)
    {
        return 0;
    }

    if (commande->id <= 0)
    {
        return 0;
    }

    /*
     * 3. Chercher \0 dans les 60 cases
     *    du tableau
     *
     * memchr retourne l'adresse du premier '\0' trouvé.
     * Si aucun '\0' n'est trouvé, la description n'est pas
     * une chaîne C valide.
     */
    fin_description = memchr(
        commande->description,
        '\0',
        TAILLE_DESCRIPTION
    );

    if (fin_description == NULL)
    {
        return 0;
    }

    /* 4. La description ne doit pas être vide. */
    if (commande->description[0] == '\0')
    {
        return 0;
    }

    /*
     * 5. Vérifier tous les caractères de la description.
     *    On arrête la boucle lorsqu'on atteint '\0'.
     */
    for (i = 0; commande->description[i] != '\0'; i++)
    {
        if (commande->description[i] == ';' ||
            commande->description[i] == '\n' ||
            commande->description[i] == '\r')
        {
            return 0;
        }
    }

    /*
     * 6. Le pointeur demandeur doit pointer vers
     *    une chaîne existante.
     */
    if (commande->demandeur == NULL)
    {
        return 0;
    }

    /* 7. Le nom du demandeur ne doit pas être vide. */
    if (commande->demandeur[0] == '\0')
    {
        return 0;
    }

    /*
     * 8. Vérifier les caractères du nom du demandeur.
     *    Sa taille est dynamique, donc on parcourt jusqu'au '\0'.
     */
    for (i = 0; commande->demandeur[i] != '\0'; i++)
    {
        if (commande->demandeur[i] == ';' ||
            commande->demandeur[i] == '\n' ||
            commande->demandeur[i] == '\r')
        {
            return 0;
        }
    }

    /* 9. La durée d'impression doit être positive. */
    if (commande->duree <= 0)
    {
        return 0;
    }

    /* 10. La priorité doit être 1, 2 ou 3. */
    if (commande->priorite < 1 || commande->priorite > 3)
    {
        return 0;
    }

    /* 11. La minute d'arrivée ne peut pas être négative. */
    if (commande->arrivee < 0)
    {
        return 0;
    }

    /*
     * Toutes les vérifications ont réussi.
     * debut et fin ne doivent pas être validés ici.
     */
    return 1;
}

Commande *commande_initialiser(int id, const char *description, const char *demandeur,
                               int duree, int priorite, int arrivee)
{

        if (description == NULL || demandeur == NULL)
        {
            return NULL;
        }

        if (strlen(description) >= TAILLE_DESCRIPTION)
        {
            return NULL;
        }

        Commande *commande = malloc(sizeof(Commande));

        if (commande == NULL)
        {
            return NULL;
        }

        commande->demandeur = NULL;

        commande->id = id;
        strcpy(commande->description, description);
        commande->duree = duree;
        commande->priorite = priorite;
        commande->arrivee = arrivee;
        commande->debut = -1;
        commande->fin = -1;

        commande->demandeur = malloc(strlen(demandeur) + 1);

        if (commande->demandeur == NULL)
        {
            commande_liberer(commande);
            return NULL;
        }

        strcpy(commande->demandeur, demandeur);

        if (commande_est_valide(commande) == 0)
        {
            commande_liberer(commande);
            return NULL;
        }

        return commande;
    }



void commande_liberer(Commande *commande)
{
        if (commande == NULL)
        {
            return;
        }

        free(commande->demandeur);
        free(commande);
    }


