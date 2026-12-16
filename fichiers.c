#include "fichiers.h"
#include "lecture.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* FOURNIE - fonction complete, a conserver. */
static Commande *analyser_commande(char *ligne)
{
    char *champs[6];
    char *separateur;
    int id, duree, priorite, arrivee;
    int i;
    champs[0] = ligne;
    for (i = 0; i < 5; ++i) {
        separateur = strchr(champs[i], ';');
        if (separateur == NULL) {
            return NULL;
        }
        *separateur = '\0';
        champs[i + 1] = separateur + 1;
    }
    if (strchr(champs[5], ';') != NULL ||
        !lecture_entier(champs[0], &id) ||
        !lecture_entier(champs[3], &duree) ||
        !lecture_entier(champs[4], &priorite) ||
        !lecture_entier(champs[5], &arrivee)) {
        return NULL;
    }
    return commande_initialiser(id, champs[1], champs[2], duree, priorite, arrivee);
}

int fichiers_charger_commandes(const char *nom_fichier, Atelier *atelier)
{
    /* DONE - MEMBRE C : fichiers_charger_commandes.*/
    if (nom_fichier == NULL || atelier == NULL)
    {
        return 0;
    }

    FILE *fichier = fopen(nom_fichier, "r");

    if (fichier == NULL)
    {
        return 0;
    }

    Atelier *temporaire = atelier_initialiser();

    if (temporaire == NULL)
    {
        fclose(fichier);
        return 0;
    }

    int succes = 1;
    int resultat;
    char *ligne = NULL;

    while ((resultat = lecture_ligne(fichier, &ligne)) == LECTURE_OK)
    {
        Commande *commande = analyser_commande(ligne);

        free(ligne);
        ligne = NULL;

        if (commande == NULL)
        {
            succes = 0;
            break;
        }

        if (atelier_ajouter(temporaire, commande) == 0)
        {
            commande_liberer(commande);
            succes = 0;
            break;
        }
    }

    free(ligne);

    if (resultat == LECTURE_ERREUR)
    {
        succes = 0;
    }

    if (fclose(fichier) != 0)
    {
        succes = 0;
    }

    if (succes == 0)
    {
        atelier_liberer(temporaire);
        return 0;
    }

    Atelier ancien = *atelier;

    *atelier = *temporaire;

    *temporaire = ancien;

    atelier_liberer(temporaire);

    return 1;
}

int fichiers_sauvegarder_resultats(const char *nom_fichier, const Atelier *atelier)
{
    /* DONE - MEMBRE C : fichiers_sauvegarder_resultats.*/
    if (nom_fichier == NULL || atelier == NULL)
    {
        return 0;
    }

    if (atelier->simulation_valide == 0)
    {
        return 0;
    }

    FILE *fichier = fopen(nom_fichier, "w");

    if (fichier == NULL)
    {
        return 0;
    }

    int succes = 1;

    if (fprintf(fichier,
        "id;description;demandeur;arrivee;duree;priorite;debut;fin;attente\n") < 0)
    {
        succes = 0;
    }

    for (int i = 0; i < atelier->nb_commandes && succes; i++)
    {
        const Commande *commande = atelier->commandes[i];

        int attente = commande->debut - commande->arrivee;

        if (fprintf(fichier, "%d;%s;%s;%d;%d;%d;%d;%d;%d\n",
            commande->id,
            commande->description,
            commande->demandeur,
            commande->arrivee,
            commande->duree,
            commande->priorite,
            commande->debut,
            commande->fin,
            attente) < 0)
        {
            succes = 0;
        }
    }

    if (fclose(fichier) != 0)
    {
        succes = 0;
    }

    return succes;
}

