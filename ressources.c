#include "gestion.h"
#include <stdio.h>
#include <string.h>

int rechercherRessource(int id)
{
    int i;

    for (i = 0; i < nbRessources; i++)
    {
        if (ressources[i].id == id)
            return i;
    }

    return -1;
}

void ajouterRessource(void)
{
    Ressource r;

    if (nbRessources >= MAX)
    {
        printf("\nLe tableau est plein !\n");
        return;
    }

    printf("\n========== AJOUTER UNE RESSOURCE ==========\n");

    printf("ID : ");
    lireEntier(&r.id);

    if (r.id <= 0)
    {
        printf("ID invalide !\n");
        return;
    }

    if (rechercherRessource(r.id) != -1)
    {
        printf("Cet ID existe deja !\n");
        return;
    }

    printf("Nom (CPU / RAM / Stockage / Bande passante) : ");
    lireTexte(r.nom, sizeof(r.nom));

    printf("Unite : ");
    lireTexte(r.unite, sizeof(r.unite));

    printf("Quantite totale : ");
    lireReel(&r.quantiteTotale);

    printf("Quantite utilisee : ");
    lireReel(&r.quantiteUtilisee);

    if (r.quantiteTotale < 0 ||
        r.quantiteUtilisee < 0 ||
        r.quantiteUtilisee > r.quantiteTotale)
    {
        printf("Quantites invalides !\n");
        return;
    }

    r.quantiteDisponible =
        r.quantiteTotale - r.quantiteUtilisee;

    ressources[nbRessources] = r;
    nbRessources++;

    sauvegarderRessources();
    declencherAlerteRessource(r.id);

    printf("\nRessource ajoutee avec succes !\n");
}

void afficherRessources(void)
{
    int i;

    printf("\n========== RESSOURCES DU DATA CENTER ==========\n");

    if (nbRessources == 0)
    {
        printf("Aucune ressource disponible.\n");
        return;
    }

    printf("%-5s %-20s %-12s %-12s %-12s %-12s\n",
           "ID", "Nom", "Unite", "Totale",
           "Utilisee", "Disponible");

    for (i = 0; i < nbRessources; i++)
    {
        printf("%-5d %-20s %-12s %-12.2f %-12.2f %-12.2f\n",
               ressources[i].id,
               ressources[i].nom,
               ressources[i].unite,
               (double)ressources[i].quantiteTotale,
               (double)ressources[i].quantiteUtilisee,
               (double)ressources[i].quantiteDisponible);
    }
}

void rechercherUneRessource(void)
{
    int id;
    int pos;

    printf("\nDonner l'ID de la ressource : ");
    lireEntier(&id);

    pos = rechercherRessource(id);

    if (pos == -1)
    {
        printf("Ressource introuvable !\n");
        return;
    }

    printf("\nRessource trouvee :\n");
    printf("ID : %d\n", ressources[pos].id);
    printf("Nom : %s\n", ressources[pos].nom);
    printf("Unite : %s\n", ressources[pos].unite);
    printf("Quantite totale : %.2f\n", (double)ressources[pos].quantiteTotale);
    printf("Quantite utilisee : %.2f\n", (double)ressources[pos].quantiteUtilisee);
    printf("Quantite disponible : %.2f\n", (double)ressources[pos].quantiteDisponible);
}

void modifierRessource(void)
{
    int id;
    int pos;
    float totale;
    float utilisee;

    printf("\nID de la ressource a modifier : ");
    lireEntier(&id);

    pos = rechercherRessource(id);

    if (pos == -1)
    {
        printf("Ressource introuvable !\n");
        return;
    }

    printf("Nouveau nom : ");
    lireTexte(ressources[pos].nom, sizeof(ressources[pos].nom));

    printf("Nouvelle unite : ");
    lireTexte(ressources[pos].unite, sizeof(ressources[pos].unite));

    printf("Nouvelle quantite totale : ");
    lireReel(&totale);

    printf("Nouvelle quantite utilisee : ");
    lireReel(&utilisee);

    if (totale < 0 || utilisee < 0 || utilisee > totale)
    {
        printf("Quantites invalides !\n");
        return;
    }

    ressources[pos].quantiteTotale = totale;
    ressources[pos].quantiteUtilisee = utilisee;
    ressources[pos].quantiteDisponible = totale - utilisee;

    sauvegarderRessources();
    declencherAlerteRessource(id);

    printf("\nRessource modifiee avec succes !\n");
}

void supprimerRessource(void)
{
    int id;
    int pos;
    int i;

    printf("\nID de la ressource a supprimer : ");
    lireEntier(&id);

    pos = rechercherRessource(id);

    if (pos == -1)
    {
        printf("Ressource introuvable !\n");
        return;
    }

    for (i = pos; i < nbRessources - 1; i++)
    {
        ressources[i] = ressources[i + 1];
    }

    nbRessources--;

    sauvegarderRessources();

    printf("\nRessource supprimee avec succes !\n");
}

void verifierDisponibilite(void)
{
    int id;
    int pos;

    printf("\nDonner l'ID de la ressource : ");
    lireEntier(&id);

    pos = rechercherRessource(id);

    if (pos == -1)
    {
        printf("Ressource introuvable !\n");
        return;
    }

    printf("\nRessource : %s\n", ressources[pos].nom);
    printf("Quantite disponible : %.2f %s\n",
           (double)ressources[pos].quantiteDisponible,
           ressources[pos].unite);

    if (ressources[pos].quantiteDisponible <= 0)
        printf("Statut : Indisponible\n");
    else
        printf("Statut : Disponible\n");
}

float calculerQuantiteTotale(void)
{
    int i;
    float total = 0;

    for (i = 0; i < nbRessources; i++)
    {
        total += ressources[i].quantiteDisponible;
    }

    return total;
}

void sauvegarderRessources(void)
{
    FILE *f;
    int i;

    f = fopen("ressources.txt", "w");

    if (f == NULL)
    {
        printf("Erreur : impossible d'ouvrir ressources.txt !\n");
        return;
    }

    for (i = 0; i < nbRessources; i++)
    {
        fprintf(f, "%d;%s;%s;%.2f;%.2f;%.2f\n",
                ressources[i].id,
                ressources[i].nom,
                ressources[i].unite,
                (double)ressources[i].quantiteTotale,
                (double)ressources[i].quantiteUtilisee,
                (double)ressources[i].quantiteDisponible);
    }

    fclose(f);
}

void chargerRessources(void)
{
    FILE *f;
    Ressource r;

    nbRessources = 0;

    f = fopen("ressources.txt", "r");

    if (f == NULL)
    {
        printf("Fichier ressources.txt introuvable !\n");
        return;
    }

    while (nbRessources < MAX &&
           fscanf(f, "%d;%49[^;];%19[^;];%f;%f;%f",
                  &r.id,
                  r.nom,
                  r.unite,
                  &r.quantiteTotale,
                  &r.quantiteUtilisee,
                  &r.quantiteDisponible) == 6)
    {
        ressources[nbRessources] = r;
        nbRessources++;
    }

    fclose(f);

    printf("%d ressources chargees avec succes !\n", nbRessources);
}

void menuRessources(void)
{
    int choix = -1;

    do
    {
        printf("\n====================================\n");
        printf("       GESTION DES RESSOURCES       \n");
        printf("====================================\n");
        printf("1. Ajouter une ressource\n");
        printf("2. Afficher les ressources\n");
        printf("3. Rechercher une ressource\n");
        printf("4. Modifier une ressource\n");
        printf("5. Supprimer une ressource\n");
        printf("6. Verifier la disponibilite\n");
        printf("7. Calculer quantite disponible totale\n");
        printf("0. Retour au menu principal\n");

        printf("\nVotre choix : ");
        lireEntier(&choix);

        switch (choix)
        {
            case 1: ajouterRessource(); break;
            case 2: afficherRessources(); break;
            case 3: rechercherUneRessource(); break;
            case 4: modifierRessource(); break;
            case 5: supprimerRessource(); break;
            case 6: verifierDisponibilite(); break;
            case 7:
                printf("Quantite disponible totale : %.2f\n",
                       (double)calculerQuantiteTotale());
                break;
            case 0: printf("Retour au menu principal...\n"); break;
            default: printf("Choix invalide !\n");
        }
    } while (choix != 0);
}