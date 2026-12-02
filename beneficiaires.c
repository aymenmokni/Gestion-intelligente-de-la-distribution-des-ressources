#include "gestion.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Noeud *rechercherBeneficiaire(int id)
{
    Noeud *p = teteBeneficiaires;

    while (p != NULL)
    {
        if (p->info.id == id)
            return p;
        p = p->suivant;
    }

    return NULL;
}

void ajouterBeneficiaire(void)
{
    Beneficiaire b;
    Noeud *nouveau;
    Noeud *p;

    printf("\n===== AJOUTER UN CLIENT =====\n");

    printf("ID : ");
    lireEntier(&b.id);

    if (b.id <= 0 || rechercherBeneficiaire(b.id) != NULL)
    {
        printf("ID invalide ou deja existant !\n");
        return;
    }

    printf("Nom : ");
    lireTexte(b.nom, sizeof(b.nom));

    printf("Prenom : ");
    lireTexte(b.prenom, sizeof(b.prenom));

    printf("Age : ");
    lireEntier(&b.age);

    if (b.age < 0)
    {
        printf("Age invalide !\n");
        return;
    }

    printf("Adresse : ");
    lireTexte(b.adresse, sizeof(b.adresse));

    printf("Telephone : ");
    lireTexte(b.telephone, sizeof(b.telephone));

    printf("Niveau SLA / Type (Critique_SLA3 / Business_SLA2 / Standard_SLA1) : ");
    lireTexte(b.typeAide, sizeof(b.typeAide));

    nouveau = (Noeud *)malloc(sizeof(Noeud));

    if (nouveau == NULL)
    {
        printf("Erreur allocation memoire !\n");
        return;
    }

    nouveau->info = b;
    nouveau->suivant = NULL;

    if (teteBeneficiaires == NULL)
    {
        teteBeneficiaires = nouveau;
    }
    else
    {
        p = teteBeneficiaires;
        while (p->suivant != NULL)
            p = p->suivant;
        p->suivant = nouveau;
    }

    sauvegarderBeneficiaires();

    printf("Client ajoute avec succes !\n");
}

void afficherBeneficiaires(void)
{
    Noeud *p = teteBeneficiaires;

    printf("\n========== LISTE DES CLIENTS ==========\n");

    if (p == NULL)
    {
        printf("Aucun client disponible.\n");
        return;
    }

    printf("%-6s %-15s %-15s %-6s %-20s %-15s %-18s\n",
           "ID", "Nom", "Prenom", "Age",
           "Adresse", "Telephone", "Niveau SLA");

    while (p != NULL)
    {
        printf("%-6d %-15s %-15s %-6d %-20s %-15s %-18s\n",
               p->info.id,
               p->info.nom,
               p->info.prenom,
               p->info.age,
               p->info.adresse,
               p->info.telephone,
               p->info.typeAide);

        p = p->suivant;
    }
}

void rechercherEtAfficherBeneficiaire(void)
{
    int id;
    Noeud *p;

    printf("Donner ID du client : ");
    lireEntier(&id);

    p = rechercherBeneficiaire(id);

    if (p == NULL)
    {
        printf("Client introuvable !\n");
        return;
    }

    printf("\nClient trouve :\n");
    printf("ID : %d\n", p->info.id);
    printf("Nom : %s\n", p->info.nom);
    printf("Prenom : %s\n", p->info.prenom);
    printf("Age : %d\n", p->info.age);
    printf("Adresse : %s\n", p->info.adresse);
    printf("Telephone : %s\n", p->info.telephone);
    printf("Niveau SLA : %s\n", p->info.typeAide);
}
void modifierBeneficiaire(void)
{
    int id;
    Noeud *p;

    printf("Donner ID du client a modifier : ");
    lireEntier(&id);

    p = rechercherBeneficiaire(id);

    if (p == NULL)
    {
        printf("Client introuvable !\n");
        return;
    }

    printf("Nouveau nom : ");
    lireTexte(p->info.nom, sizeof(p->info.nom));

    printf("Nouveau prenom : ");
    lireTexte(p->info.prenom, sizeof(p->info.prenom));

    printf("Nouvel age : ");
    lireEntier(&p->info.age);

    if (p->info.age < 0)
    {
        printf("Age invalide !\n");
        return;
    }

    printf("Nouvelle adresse : ");
    lireTexte(p->info.adresse, sizeof(p->info.adresse));

    printf("Nouveau telephone : ");
    lireTexte(p->info.telephone, sizeof(p->info.telephone));

    printf("Nouveau niveau SLA : ");
    lireTexte(p->info.typeAide, sizeof(p->info.typeAide));

    sauvegarderBeneficiaires();

    printf("Client modifie avec succes !\n");
}

void supprimerBeneficiaire(void)
{
    int id;
    Noeud *p;
    Noeud *precedent = NULL;

    printf("Donner ID du client a supprimer : ");
    lireEntier(&id);

    p = teteBeneficiaires;

    while (p != NULL && p->info.id != id)
    {
        precedent = p;
        p = p->suivant;
    }

    if (p == NULL)
    {
        printf("Client introuvable !\n");
        return;
    }

    if (precedent == NULL)
    {
        teteBeneficiaires = p->suivant;
    }
    else
    {
        precedent->suivant = p->suivant;
    }

    free(p);

    sauvegarderBeneficiaires();

    printf("Client supprime avec succes !\n");
}

void sauvegarderBeneficiaires(void)
{
    FILE *f;
    Noeud *p;

    f = fopen("beneficiaires.txt", "w");

    if (f == NULL)
    {
        printf("Erreur ouverture beneficiaires.txt !\n");
        return;
    }

    p = teteBeneficiaires;

    while (p != NULL)
    {
        fprintf(f, "%d;%s;%s;%d;%s;%s;%s\n",
                p->info.id,
                p->info.nom,
                p->info.prenom,
                p->info.age,
                p->info.adresse,
                p->info.telephone,
                p->info.typeAide);

        p = p->suivant;
    }

    fclose(f);
}
void chargerBeneficiaires(void)
{
    FILE *f;
    Beneficiaire b;
    Noeud *nouveau;
    Noeud *p;

    while (teteBeneficiaires != NULL)
    {
        p = teteBeneficiaires;
        teteBeneficiaires = teteBeneficiaires->suivant;
        free(p);
    }

    f = fopen("beneficiaires.txt", "r");

    if (f == NULL)
    {
        printf("Fichier beneficiaires.txt introuvable !\n");
        return;
    }

    while (fscanf(f, "%d;%49[^;];%49[^;];%d;%99[^;];%19[^;];%49[^\n]",
                  &b.id,
                  b.nom,
                  b.prenom,
                  &b.age,
                  b.adresse,
                  b.telephone,
                  b.typeAide) == 7)
    {
        nouveau = (Noeud *)malloc(sizeof(Noeud));

        if (nouveau == NULL)
        {
            printf("Erreur allocation memoire !\n");
            fclose(f);
            return;
        }

        nouveau->info = b;
        nouveau->suivant = NULL;

        if (teteBeneficiaires == NULL)
        {
            teteBeneficiaires = nouveau;
        }
        else
        {
            p = teteBeneficiaires;
            while (p->suivant != NULL)
                p = p->suivant;
            p->suivant = nouveau;
        }
    }

    fclose(f);

    printf("Beneficiaires charges avec succes !\n");
}

void menuBeneficiaires(void)
{
    int choix = -1;

    do
    {
        printf("\n====================================\n");
        printf("          GESTION DES CLIENTS       \n");
        printf("====================================\n");
        printf("1. Ajouter un client\n");
        printf("2. Afficher les clients\n");
        printf("3. Rechercher un client\n");
        printf("4. Modifier un client\n");
        printf("5. Supprimer un client\n");
        printf("0. Retour au menu principal\n");

        printf("\nVotre choix : ");
        lireEntier(&choix);

        switch (choix)
        {
            case 1: ajouterBeneficiaire(); break;
            case 2: afficherBeneficiaires(); break;
            case 3: rechercherEtAfficherBeneficiaire(); break;
            case 4: modifierBeneficiaire(); break;
            case 5: supprimerBeneficiaire(); break;
            case 0: printf("Retour au menu principal...\n"); break;
            default: printf("Choix invalide !\n");
        }
    } while (choix != 0);
}