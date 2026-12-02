#include "gestion.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Ressource ressources[MAX];
int nbRessources = 0;

Noeud *teteBeneficiaires = NULL;

FileDemandes fileDemandes = {NULL, NULL};

PileDistributions pileDistributions = {{0}, -1};

Alerte *racineAlertes = NULL;
void lireEntier(int *n)
{
    char ligne[100];
    char *fin;
    long valeur;

    while (1)
    {
        if (fgets(ligne, sizeof(ligne), stdin) == NULL)
        {
            *n = 0;
            return;
        }

        valeur = strtol(ligne, &fin, 10);

        if (fin == ligne)
        {
            printf("Valeur invalide ! Entrez un nombre : ");
            continue;
        }

        while (*fin == ' ' || *fin == '\t' ||
               *fin == '\n' || *fin == '\r')
        {
            fin++;
        }

        if (*fin != '\0')
        {
            printf("Valeur invalide ! Entrez un nombre : ");
            continue;
        }

        *n = (int)valeur;
        return;
    }
}
void lireReel(float *n)
{
    char ligne[100];
    char *fin;
    float valeur;

    while (1)
    {
        if (fgets(ligne, sizeof(ligne), stdin) == NULL)
        {
            *n = 0;
            return;
        }

        valeur = strtof(ligne, &fin);

        if (fin == ligne)
        {
            printf("Valeur invalide ! Entrez un nombre : ");
            continue;
        }

        while (*fin == ' ' || *fin == '\t' ||
               *fin == '\n' || *fin == '\r')
        {
            fin++;
        }

        if (*fin != '\0')
        {
            printf("Valeur invalide ! Entrez un nombre : ");
            continue;
        }

        *n = valeur;
        return;
    }
}

void lireTexte(char texte[], int taille)
{
    if (fgets(texte, taille, stdin) != NULL)
    {
        texte[strcspn(texte, "\n")] = '\0';
    }
}