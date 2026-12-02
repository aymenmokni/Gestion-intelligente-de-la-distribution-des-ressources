
#include "gestion.h"
#include <stdio.h>
#include <stdlib.h>

void menuPrincipal(void)
{
    int choix;

    do
    {
        printf("\n");
        printf("============================================\n");
        printf("       DATA CENTER MANAGEMENT SYSTEM        \n");
        printf("============================================\n");

        printf("1. Gestion des ressources\n");
        printf("2. Gestion des clients\n");
        printf("3. Gestion des demandes\n");
        printf("4. Gestion des distributions\n");
        printf("5. Statistiques\n");
        printf("0. Quitter\n");

        printf("\nVotre choix : ");
        lireEntier(&choix);

        switch (choix)
        {
            case 1:
                menuRessources();
                break;

            case 2:
                menuBeneficiaires();
                break;

            case 3:
                menuDemandes();
                break;

            case 4:
                menuDistributions();
                break;

            case 5:
                menuStatistiques();
                break;

            case 0:
                printf("\nFermeture du programme...\n");
                break;

            default:
                printf("\nChoix invalide ! Reessayez.\n");
        }

    } while (choix != 0);
}


/* =====================================
   FONCTION PRINCIPALE
   ===================================== */

int main(void)
{
    printf("\n");
    printf("============================================\n");
    printf("       BIENVENUE AU DATA CENTER             \n");
    printf("============================================\n");

    /* Initialisation */
    initialiserFile();
    initialiserPile();

    printf("\nChargement des donnees...\n");

    chargerRessources();
    chargerBeneficiaires();
    chargerDemandes();
    chargerPile();

    printf("\nToutes les donnees ont ete chargees.\n");

    menuPrincipal();

    sauvegarderRessources();
    sauvegarderBeneficiaires();
    sauvegarderDemandes();
    sauvegarderPile();
    sauvegarderStatistiques();

    printf("\nDonnees sauvegardees avec succes !\n");
    printf("Au revoir !\n");

    return 0;
}
