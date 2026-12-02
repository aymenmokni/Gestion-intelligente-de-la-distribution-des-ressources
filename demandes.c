#include "gestion.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void initialiserFile(void)
{
    fileDemandes.tete = NULL;
    fileDemandes.queue = NULL;
}

int estFileVide(void)
{
    return fileDemandes.tete == NULL;
}


void enfiler(Demande d)
{
    NoeudFile *nouveau;

    nouveau = (NoeudFile *)malloc(sizeof(NoeudFile));

    if (nouveau == NULL)
    {
        printf("Erreur allocation memoire !\n");
        return;
    }

    nouveau->info = d;
    nouveau->suivant = NULL;

    if (estFileVide())
    {
        fileDemandes.tete = nouveau;
        fileDemandes.queue = nouveau;
    }
    else
    {
        fileDemandes.queue->suivant = nouveau;
        fileDemandes.queue = nouveau;
    }
}

int defiler(Demande *d)
{
    NoeudFile *p;

    if (estFileVide())
        return 0;

    p = fileDemandes.tete;
    *d = p->info;

    fileDemandes.tete = p->suivant;

    if (fileDemandes.tete == NULL)
        fileDemandes.queue = NULL;

    free(p);

    return 1;
}

NoeudFile *rechercherDemande(int id)
{
    NoeudFile *p = fileDemandes.tete;

    while (p != NULL)
    {
        if (p->info.id == id)
            return p;
        p = p->suivant;
    }

    return NULL;
}

void ajouterDemande(void)
{
    Demande d;

    printf("\n========== AJOUTER UNE DEMANDE ==========\n");

    printf("ID de la demande : ");
    lireEntier(&d.id);

    if (d.id <= 0)
    {
        printf("ID invalide !\n");
        return;
    }

    if (rechercherDemande(d.id) != NULL)
    {
        printf("Cette demande existe deja !\n");
        return;
    }

    printf("ID du client : ");
    lireEntier(&d.idBeneficiaire);

    if (rechercherBeneficiaire(d.idBeneficiaire) == NULL)
    {
        printf("Client introuvable !\n");
        return;
    }

    printf("ID de la ressource : ");
    lireEntier(&d.idRessource);

    if (rechercherRessource(d.idRessource) == -1)
    {
        printf("Ressource introuvable !\n");
        return;
    }

    printf("Quantite demandee : ");
    lireReel(&d.quantite);

    if (d.quantite <= 0)
    {
        printf("Quantite invalide !\n");
        return;
    }

    strcpy(d.statut, "En attente");

    enfiler(d);

    sauvegarderDemandes();

    printf("Demande ajoutee dans la file FIFO !\n");
}

void afficherDemandes(void)
{
    NoeudFile *p = fileDemandes.tete;

    printf("\n========== LISTE DES DEMANDES ==========\n");

    if (estFileVide())
    {
        printf("Aucune demande en attente.\n");
        return;
    }

    printf("%-8s %-12s %-12s %-12s %-20s\n",
           "ID", "ID Client", "ID Ressource",
           "Quantite", "Statut");

    while (p != NULL)
    {
        printf("%-8d %-12d %-12d %-12.2f %-20s\n",
               p->info.id,
               p->info.idBeneficiaire,
               p->info.idRessource,
               (double)p->info.quantite,
               p->info.statut);

        p = p->suivant;
    }
}

void rechercherUneDemande(void)
{
    int id;
    NoeudFile *p;

    printf("ID de la demande : ");
    lireEntier(&id);

    p = rechercherDemande(id);

    if (p == NULL)
    {
        printf("Demande introuvable dans la file !\n");
        return;
    }

    printf("\nDemande trouvee :\n");
    printf("ID : %d\n", p->info.id);
    printf("ID Client : %d\n", p->info.idBeneficiaire);
    printf("ID Ressource : %d\n", p->info.idRessource);
    printf("Quantite : %.2f\n", (double)p->info.quantite);
    printf("Statut : %s\n", p->info.statut);
}

void traiterDemande(void)
{
    Demande d;

    if (!defiler(&d))
    {
        printf("La file est vide !\n");
        return;
    }

    printf("\nDemande retiree de la file FIFO :\n");
    printf("ID : %d\n", d.id);
    printf("ID Client : %d\n", d.idBeneficiaire);
    printf("ID Ressource : %d\n", d.idRessource);
    printf("Quantite : %.2f\n", (double)d.quantite);

    sauvegarderDemandes();

    printf("Demande traitee (retiree de la file) !\n");
}
void premiereDemande(void)
{
    Demande d;

    if (estFileVide())
    {
        printf("La file est vide !\n");
        return;
    }

    d = fileDemandes.tete->info;

    printf("\nPremiere demande a traiter :\n");
    printf("ID : %d\n", d.id);
    printf("Client : %d\n", d.idBeneficiaire);
    printf("Ressource : %d\n", d.idRessource);
    printf("Quantite : %.2f\n", (double)d.quantite);
    printf("Statut : %s\n", d.statut);
}

void sauvegarderDemandes(void)
{
    FILE *f;
    NoeudFile *p;

    f = fopen("demandes.txt", "w");

    if (f == NULL)
    {
        printf("Erreur ouverture demandes.txt !\n");
        return;
    }

    p = fileDemandes.tete;

    while (p != NULL)
    {
        fprintf(f, "%d;%d;%d;%.2f;%s\n",
                p->info.id,
                p->info.idBeneficiaire,
                p->info.idRessource,
                (double)p->info.quantite,
                p->info.statut);

        p = p->suivant;
    }

    fclose(f);
}

void chargerDemandes(void)
{
    FILE *f;
    Demande d;

    initialiserFile();

    f = fopen("demandes.txt", "r");

    if (f == NULL)
    {
        printf("Fichier demandes.txt introuvable !\n");
        return;
    }

    while (fscanf(f, "%d;%d;%d;%f;%19[^\n]",
                  &d.id,
                  &d.idBeneficiaire,
                  &d.idRessource,
                  &d.quantite,
                  d.statut) == 5)
    {
        enfiler(d);
    }

    fclose(f);

    printf("Demandes chargees dans la file FIFO !\n");
}

void menuDemandes(void)
{
    int choix = -1;

    do
    {
        printf("\n====================================\n");
        printf("          GESTION DES DEMANDES      \n");
        printf("====================================\n");
        printf("1. Ajouter une demande\n");
        printf("2. Afficher les demandes\n");
        printf("3. Rechercher une demande\n");
        printf("4. Traiter la premiere demande\n");
        printf("5. Afficher la premiere demande\n");
        printf("0. Retour au menu principal\n");

        printf("\nVotre choix : ");
        lireEntier(&choix);

        switch (choix)
        {
            case 1: ajouterDemande(); break;
            case 2: afficherDemandes(); break;
            case 3: rechercherUneDemande(); break;
            case 4: traiterDemande(); break;
            case 5: premiereDemande(); break;
            case 0: printf("Retour au menu principal...\n"); break;
            default: printf("Choix invalide !\n");
        }
    } while (choix != 0);
}