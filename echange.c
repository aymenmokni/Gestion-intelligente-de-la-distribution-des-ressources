#include "gestion.h"

EchangeRessource historiqueEchanges[MAX];
int nbEchanges = 0;

void sauvegarderEchanges(void)
{
    FILE *f = fopen("echange.txt", "w");
    int i;

    if (f == NULL)
        return;

    for (i = 0; i < nbEchanges; i++)
    {
        fprintf(f, "%d;%d;%d;%d;%.2f;%.2f\n",
                historiqueEchanges[i].id,
                historiqueEchanges[i].idDonneur,
                historiqueEchanges[i].idReceveur,
                historiqueEchanges[i].idRessource,
                (double)historiqueEchanges[i].quantiteEchangee,
                (double)historiqueEchanges[i].economieRealisee);
    }

    fclose(f);
}

void chargerEchanges(void)
{
    FILE *f = fopen("echange.txt", "r");
    EchangeRessource e;

    nbEchanges = 0;

    if (f == NULL)
        return;

    while (nbEchanges < MAX &&
           fscanf(f, "%d;%d;%d;%d;%f;%f",
                  &e.id,
                  &e.idDonneur,
                  &e.idReceveur,
                  &e.idRessource,
                  &e.quantiteEchangee,
                  &e.economieRealisee) == 6)
    {
        historiqueEchanges[nbEchanges] = e;
        nbEchanges++;
    }

    fclose(f);
}

int trouverDonneurSurplus(int idRessource, float qteNecessaire, int idReceveur)
{
    int i;

    for (i = pileDistributions.sommet; i >= 0; i--)
    {
        if (pileDistributions.elements[i].idRessource == idRessource &&
            pileDistributions.elements[i].idBeneficiaire != idReceveur &&
            pileDistributions.elements[i].quantite >= qteNecessaire * 1.5f)
        {
            return i;
        }
    }

    return -1;
}

void executerEchangeIntelligent(void)
{
    NoeudFile *p = fileDemandes.tete;
    int posRes;
    int idxPile;
    EchangeRessource ech;
    int echangeEffectue = 0;

    printf("\n========== SMART RESOURCE EXCHANGE (AUTO) ==========\n");

    if (estFileVide())
    {
        printf("Aucune demande en attente a traiter.\n");
        return;
    }

    while (p != NULL)
    {
        posRes = rechercherRessource(p->info.idRessource);

        if (posRes != -1 && p->info.quantite > ressources[posRes].quantiteDisponible)
        {
            idxPile = trouverDonneurSurplus(p->info.idRessource,
                                            p->info.quantite,
                                            p->info.idBeneficiaire);

            if (idxPile != -1 && nbEchanges < MAX)
            {
                pileDistributions.elements[idxPile].quantite -= p->info.quantite;

                ech.id = nbEchanges + 1;
                ech.idDonneur = pileDistributions.elements[idxPile].idBeneficiaire;
                ech.idReceveur = p->info.idBeneficiaire;
                ech.idRessource = p->info.idRessource;
                ech.quantiteEchangee = p->info.quantite;
                ech.economieRealisee = p->info.quantite * 12.5f;

                historiqueEchanges[nbEchanges] = ech;
                nbEchanges++;

                strcpy(p->info.statut, "Satisfait_Echange");

                sauvegarderPile();
                sauvegarderDemandes();
                sauvegarderEchanges();

                printf("[ECHANGE REUSSI] %.2f %s transferes du Client #%d vers Client #%d !\n",
                       (double)ech.quantiteEchangee,
                       ressources[posRes].unite,
                       ech.idDonneur,
                       ech.idReceveur);
                printf("Economie energetique / cout : %.2f DT\n", (double)ech.economieRealisee);

                echangeEffectue = 1;
            }
        }
        p = p->suivant;
    }

    if (!echangeEffectue)
    {
        printf("Aucun echange requis ou aucun surplus disponible chez les clients.\n");
    }
}

void simulerTrocEntreClients(void)
{
    int idDonneur;
    int idReceveur;
    int idRessource;
    float qte;
    int i;
    int trouve = -1;
    int posRes;
    EchangeRessource ech;

    printf("\n========== ECHANGE MANUEL ENTRE CLIENTS ==========\n");

    printf("ID Client Donneur (celui qui cede le surplus) : ");
    lireEntier(&idDonneur);

    printf("ID Client Receveur (celui qui recoit) : ");
    lireEntier(&idReceveur);

    if (rechercherBeneficiaire(idDonneur) == NULL ||
        rechercherBeneficiaire(idReceveur) == NULL ||
        idDonneur == idReceveur)
    {
        printf("Clients invalides ou identiques !\n");
        return;
    }

    printf("ID Ressource a echanger : ");
    lireEntier(&idRessource);

    posRes = rechercherRessource(idRessource);
    if (posRes == -1)
    {
        printf("Ressource introuvable !\n");
        return;
    }

    printf("Quantite a transferer : ");
    lireReel(&qte);

    if (qte <= 0)
    {
        printf("Quantite invalide !\n");
        return;
    }

    for (i = pileDistributions.sommet; i >= 0; i--)
    {
        if (pileDistributions.elements[i].idBeneficiaire == idDonneur &&
            pileDistributions.elements[i].idRessource == idRessource &&
            pileDistributions.elements[i].quantite >= qte)
        {
            trouve = i;
            break;
        }
    }

    if (trouve == -1)
    {
        printf("Le Client #%d ne possede pas assez de %s a ceder !\n",
               idDonneur, ressources[posRes].nom);
        return;
    }

    pileDistributions.elements[trouve].quantite -= qte;

    if (nbEchanges < MAX)
    {
        ech.id = nbEchanges + 1;
        ech.idDonneur = idDonneur;
        ech.idReceveur = idReceveur;
        ech.idRessource = idRessource;
        ech.quantiteEchangee = qte;
        ech.economieRealisee = qte * 12.5f;

        historiqueEchanges[nbEchanges] = ech;
        nbEchanges++;
    }

    sauvegarderPile();
    sauvegarderEchanges();

    printf("Transfert de %.2f %s effectue avec succes !\n",
           (double)qte, ressources[posRes].unite);
}

void afficherHistoriqueEchanges(void)
{
    int i;

    printf("\n========== HISTORIQUE SMART EXCHANGE ==========\n");

    if (nbEchanges == 0)
    {
        printf("Aucun echange enregistre.\n");
        return;
    }

    printf("%-6s %-10s %-10s %-12s %-12s %-12s\n",
           "ID", "Donneur", "Receveur", "Ressource", "Quantite", "Economie");

    for (i = 0; i < nbEchanges; i++)
    {
        printf("%-6d %-10d %-10d %-12d %-12.2f %-12.2f\n",
               historiqueEchanges[i].id,
               historiqueEchanges[i].idDonneur,
               historiqueEchanges[i].idReceveur,
               historiqueEchanges[i].idRessource,
               (double)historiqueEchanges[i].quantiteEchangee,
               (double)historiqueEchanges[i].economieRealisee);
    }
}

void menuEchangeRessources(void)
{
    int choix = -1;

    chargerEchanges();

    do
    {
        printf("\n====================================\n");
        printf("    SMART RESOURCE EXCHANGE SYSTEM  \n");
        printf("====================================\n");
        printf("1. Lancer la reallocation intelligente (Auto)\n");
        printf("2. Transferer un surplus entre deux clients\n");
        printf("3. Afficher l'historique des echanges\n");
        printf("0. Retour au menu principal\n");

        printf("\nVotre choix : ");
        lireEntier(&choix);

        switch (choix)
        {
            case 1:
                executerEchangeIntelligent();
                break;
            case 2:
                simulerTrocEntreClients();
                break;
            case 3:
                afficherHistoriqueEchanges();
                break;
            case 0:
                printf("Retour au menu principal...\n");
                break;
            default:
                printf("Choix invalide !\n");
        }
    } while (choix != 0);
}