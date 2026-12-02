#include "gestion.h"
#include <stdio.h>

int nombreRessources(void)
{
    return nbRessources;
}

int nombreClients(void)
{
    int compteur = 0;
    Noeud *p = teteBeneficiaires;

    while (p != NULL)
    {
        compteur++;
        p = p->suivant;
    }

    return compteur;
}

int nombreDemandes(void)
{
    int compteur = 0;
    NoeudFile *p = fileDemandes.tete;

    while (p != NULL)
    {
        compteur++;
        p = p->suivant;
    }

    return compteur;
}

int nombreDistributions(void)
{
    return pileDistributions.sommet + 1;
}

float tauxUtilisation(int id)
{
    int pos;

    pos = rechercherRessource(id);

    if (pos == -1)
        return -1.0f;

    if (ressources[pos].quantiteTotale <= 0)
        return 0.0f;

    return ((float)ressources[pos].quantiteUtilisee /
            ressources[pos].quantiteTotale) * 100.0f;
}

void afficherStatistiques(void)
{
    int i;

    printf("\n");
    printf("========================================\n");
    printf("       STATISTIQUES DATA CENTER         \n");
    printf("========================================\n");

    printf("\nNombre de ressources : %d\n", nombreRessources());
    printf("Nombre de clients : %d\n", nombreClients());
    printf("Demandes en attente : %d\n", nombreDemandes());
    printf("Distributions enregistrees : %d\n", nombreDistributions());

    printf("\n========== ETAT DES RESSOURCES ==========\n");

    if (nbRessources == 0)
    {
        printf("Aucune ressource disponible.\n");
        return;
    }

    printf("%-20s %-12s %-12s %-12s\n",
           "Ressource", "Totale", "Utilisee", "Taux %");

    for (i = 0; i < nbRessources; i++)
    {
        printf("%-20s %-12.2f %-12.2f %-12.2f\n",
               ressources[i].nom,
               (double)ressources[i].quantiteTotale,
               (double)ressources[i].quantiteUtilisee,
               (double)tauxUtilisation(ressources[i].id));
    }
}

void afficherDisponibilites(void)
{
    int i;

    printf("\n========== DISPONIBILITE ==========\n");

    if (nbRessources == 0)
    {
        printf("Aucune ressource disponible.\n");
        return;
    }

    for (i = 0; i < nbRessources; i++)
    {
        printf("%s : %.2f %s disponibles\n",
               ressources[i].nom,
               (double)ressources[i].quantiteDisponible,
               ressources[i].unite);
    }
}

void sauvegarderStatistiques(void)
{
    FILE *f;
    int i;

    f = fopen("statistiques.txt", "w");

    if (f == NULL)
    {
        printf("Erreur ouverture statistiques.txt !\n");
        return;
    }

    fprintf(f, "STATISTIQUES DATA CENTER\n");
    fprintf(f, "Nombre de ressources : %d\n", nombreRessources());
    fprintf(f, "Nombre de clients : %d\n", nombreClients());
    fprintf(f, "Demandes en attente : %d\n", nombreDemandes());
    fprintf(f, "Distributions enregistrees : %d\n", nombreDistributions());

    fprintf(f, "\nETAT DES RESSOURCES\n");

    for (i = 0; i < nbRessources; i++)
    {
        fprintf(f,
                "%s ; Totale : %.2f ; Utilisee : %.2f ; Disponible : %.2f ; Taux : %.2f%%\n",
                ressources[i].nom,
                (double)ressources[i].quantiteTotale,
                (double)ressources[i].quantiteUtilisee,
                (double)ressources[i].quantiteDisponible,
                (double)tauxUtilisation(ressources[i].id));
    }

    fclose(f);

    printf("Statistiques sauvegardees avec succes !\n");
}

void menuStatistiques(void)
{
    int choix = -1;

    do
    {
        printf("\n====================================\n");
        printf("       MENU STATISTIQUES            \n");
        printf("====================================\n");
        printf("1. Afficher les statistiques generales\n");
        printf("2. Afficher la disponibilite des ressources\n");
        printf("3. Sauvegarder les statistiques\n");
        printf("0. Retour au menu principal\n");

        printf("\nVotre choix : ");
        lireEntier(&choix);

        switch (choix)
        {
            case 1: afficherStatistiques(); break;
            case 2: afficherDisponibilites(); break;
            case 3: sauvegarderStatistiques(); break;
            case 0: printf("Retour au menu principal...\n"); break;
            default: printf("Choix invalide !\n");
        }
    } while (choix != 0);
}