#include "gestion.h"
#include <stdio.h>
#include <stdlib.h>

void initialiserPile(void)
{
    pileDistributions.sommet = -1;
}

int estPileVide(void)
{
    return pileDistributions.sommet == -1;
}

int estPilePleine(void)
{
    return pileDistributions.sommet >= MAX - 1;
}

int empiler(Distribution d)
{
    if (estPilePleine())
    {
        printf("La pile est pleine !\n");
        return 0;
    }

    pileDistributions.sommet++;
    pileDistributions.elements[pileDistributions.sommet] = d;

    return 1;
}

int depiler(Distribution *d)
{
    if (estPileVide())
    {
        printf("La pile est vide !\n");
        return 0;
    }

    *d = pileDistributions.elements[pileDistributions.sommet];
    pileDistributions.sommet--;

    return 1;
}

int consulterSommet(Distribution *d)
{
    if (estPileVide())
        return 0;

    *d = pileDistributions.elements[pileDistributions.sommet];

    return 1;
}

void afficherDistributions(void)
{
    int i;

    printf("\n========== HISTORIQUE DES DISTRIBUTIONS ==========\n");

    if (estPileVide())
    {
        printf("Aucune distribution disponible.\n");
        return;
    }

    printf("%-8s %-12s %-12s %-12s %-12s\n",
           "ID", "ID Demande", "ID Client",
           "ID Ressource", "Quantite");

    for (i = pileDistributions.sommet; i >= 0; i--)
    {
        printf("%-8d %-12d %-12d %-12d %-12.2f\n",
               pileDistributions.elements[i].id,
               pileDistributions.elements[i].idDemande,
               pileDistributions.elements[i].idBeneficiaire,
               pileDistributions.elements[i].idRessource,
               (double)pileDistributions.elements[i].quantite);
    }
}

void effectuerDistribution(void)
{
    Demande d;
    Distribution dist;
    int pos;
    int i;
    int maxId = 0;

    if (estFileVide())
    {
        printf("Aucune demande en attente !\n");
        return;
    }

    if (estPilePleine())
    {
        printf("La pile des distributions est pleine !\n");
        return;
    }

    d = fileDemandes.tete->info;

    pos = rechercherRessource(d.idRessource);

    if (pos == -1)
    {
        printf("Ressource introuvable !\n");
        return;
    }

    if (d.quantite <= 0 ||
        d.quantite > ressources[pos].quantiteDisponible)
    {
        printf("Quantite disponible insuffisante ou invalide !\n");
        printf("Demandee : %.2f\n", (double)d.quantite);
        printf("Disponible : %.2f\n", (double)ressources[pos].quantiteDisponible);
        return;
    }

    for (i = 0; i <= pileDistributions.sommet; i++)
    {
        if (pileDistributions.elements[i].id > maxId)
            maxId = pileDistributions.elements[i].id;
    }

    dist.id = maxId + 1;
    dist.idDemande = d.id;
    dist.idBeneficiaire = d.idBeneficiaire;
    dist.idRessource = d.idRessource;
    dist.quantite = d.quantite;

    if (!empiler(dist))
        return;

    if (!defiler(&d))
    {
        depiler(&dist);
        printf("Erreur lors du traitement de la demande !\n");
        return;
    }

    ressources[pos].quantiteUtilisee += d.quantite;
    ressources[pos].quantiteDisponible -= d.quantite;

    sauvegarderRessources();
    sauvegarderDemandes();
    sauvegarderPile();

    printf("\nDistribution effectuee avec succes !\n");
    printf("ID Distribution : %d\n", dist.id);
    printf("ID Client : %d\n", dist.idBeneficiaire);
    printf("Ressource : %s\n", ressources[pos].nom);
    printf("Quantite distribuee : %.2f %s\n",
           (double)dist.quantite, ressources[pos].unite);

    /* Liaison automatique avec Module Complementaire 1 (ABR Alertes) */
    declencherAlerteRessource(dist.idRessource);
}

void annulerDerniereDistribution(void)
{
    Distribution d;
    int pos;

    if (!consulterSommet(&d))
    {
        printf("Aucune distribution a annuler !\n");
        return;
    }

    pos = rechercherRessource(d.idRessource);

    if (pos == -1)
    {
        printf("Ressource introuvable ! Annulation impossible.\n");
        return;
    }

    if (ressources[pos].quantiteUtilisee < d.quantite)
    {
        printf("Erreur : quantite utilisee incoherente !\n");
        return;
    }

    if (!depiler(&d))
        return;

    ressources[pos].quantiteUtilisee -= d.quantite;
    ressources[pos].quantiteDisponible += d.quantite;

    sauvegarderRessources();
    sauvegarderPile();

    printf("Derniere distribution annulee !\n");
    printf("Quantite restituee : %.2f %s\n",
           (double)d.quantite, ressources[pos].unite);
}

void sauvegarderPile(void)
{
    FILE *f;
    int i;

    f = fopen("distributions.txt", "w");

    if (f == NULL)
    {
        printf("Erreur ouverture distributions.txt !\n");
        return;
    }

    for (i = 0; i <= pileDistributions.sommet; i++)
    {
        fprintf(f, "%d;%d;%d;%d;%.2f\n",
                pileDistributions.elements[i].id,
                pileDistributions.elements[i].idDemande,
                pileDistributions.elements[i].idBeneficiaire,
                pileDistributions.elements[i].idRessource,
                (double)pileDistributions.elements[i].quantite);
    }

    fclose(f);
}

void chargerPile(void)
{
    FILE *f;
    Distribution d;

    initialiserPile();

    f = fopen("distributions.txt", "r");

    if (f == NULL)
    {
        printf("Fichier distributions.txt introuvable !\n");
        return;
    }

    while (!estPilePleine() &&
           fscanf(f, "%d;%d;%d;%d;%f",
                  &d.id,
                  &d.idDemande,
                  &d.idBeneficiaire,
                  &d.idRessource,
                  &d.quantite) == 5)
    {
        empiler(d);
    }

    fclose(f);

    printf("Historique des distributions charge !\n");
}

void menuDistributions(void)
{
    int choix = -1;
    Distribution d;

    do
    {
        printf("\n====================================\n");
        printf("       GESTION DES DISTRIBUTIONS    \n");
        printf("====================================\n");
        printf("1. Effectuer une distribution\n");
        printf("2. Afficher l'historique\n");
        printf("3. Consulter la derniere distribution\n");
        printf("4. Annuler la derniere distribution\n");
        printf("0. Retour au menu principal\n");

        printf("\nVotre choix : ");
        lireEntier(&choix);

        switch (choix)
        {
            case 1: effectuerDistribution(); break;
            case 2: afficherDistributions(); break;
            case 3:
                if (consulterSommet(&d))
                {
                    printf("\nDerniere distribution :\n");
                    printf("ID : %d\n", d.id);
                    printf("ID Demande : %d\n", d.idDemande);
                    printf("ID Client : %d\n", d.idBeneficiaire);
                    printf("ID Ressource : %d\n", d.idRessource);
                    printf("Quantite : %.2f\n", (double)d.quantite);
                }
                else
                {
                    printf("Aucune distribution disponible !\n");
                }
                break;
            case 4: annulerDerniereDistribution(); break;
            case 0: printf("Retour au menu principal...\n"); break;
            default: printf("Choix invalide !\n");
        }
    } while (choix != 0);
}