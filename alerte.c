#include "gestion.h"

void calculerPredictionEtPriorite(Alerte *a)
{
    if (a->type == 1)
    {
        if (a->evolution > 0)
            a->prediction = (a->valeur / a->evolution) * 100.0f;
        else
            a->prediction = 100.0f;

        if (a->valeur <= 0.0f || a->prediction <= 15.0f)
            a->priorite = 1;
        else if (a->prediction <= 30.0f)
            a->priorite = 2;
        else
            a->priorite = 3;
    }
    else if (a->type == 2)
    {
        a->prediction = a->valeur + a->evolution;
        if (a->prediction >= 35.0f || a->valeur >= 35.0f)
            a->priorite = 1;
        else if (a->prediction >= 28.0f || a->valeur >= 28.0f)
            a->priorite = 2;
        else
            a->priorite = 3;
    }
    else if (a->type == 3)
    {
        a->prediction = (a->valeur * 24.0f) / 1000.0f;
        if (a->valeur >= 4000.0f)
            a->priorite = 1;
        else if (a->valeur >= 3000.0f)
            a->priorite = 2;
        else
            a->priorite = 3;
    }
    else if (a->type == 4)
    {
        a->prediction = a->valeur * (1.0f + (a->evolution / 100.0f)) * 10.0f;
        if (a->prediction >= 5000.0f || a->evolution >= 70.0f)
            a->priorite = 1;
        else if (a->prediction >= 2000.0f || a->evolution >= 40.0f)
            a->priorite = 2;
        else
            a->priorite = 3;
    }
    else if (a->type == 5)
    {
        a->prediction = a->valeur;
        if (a->valeur >= 8.0f || a->evolution < 0.0f)
            a->priorite = 1;
        else if (a->valeur >= 4.0f)
            a->priorite = 2;
        else
            a->priorite = 3;
    }
    else
    {
        a->prediction = a->valeur;
        if (a->valeur >= 75.0f)
            a->priorite = 1;
        else
            a->priorite = 2;
    }
}

const char *genererRecommandation(Alerte *a)
{
    if (a->type == 1)
    {
        if (a->priorite == 1)
            return "URGENT : Bloquer allocations standard et ajouter capacite serveur.";
        if (a->priorite == 2)
            return "Planifier extension de ressource ou reequilibrer les racks.";
        return "Capacite suffisante.";
    }
    else if (a->type == 2)
    {
        if (a->priorite == 1)
            return "URGENT : Refroidissement a 100% et migrer les VMs vers rack froid.";
        if (a->priorite == 2)
            return "Verifier flux d'air et augmenter la ventilation.";
        return "Temperature normale (ASHRAE).";
    }
    else if (a->type == 3)
    {
        if (a->priorite == 1)
            return "URGENT : Basculer sur onduleur secondaire (UPS-B).";
        if (a->priorite == 2)
            return "Repartir les serveurs sur une autre ligne electrique.";
        return "Consommation electrique stable.";
    }
    else if (a->type == 4)
    {
        if (a->priorite == 1)
            return "URGENT : Activer filtrage anti-DDoS et isoler le reseau.";
        if (a->priorite == 2)
            return "Limiter le debit et verifier le pare-feu.";
        return "Trafic reseau normal.";
    }
    else if (a->type == 5)
    {
        if (a->priorite == 1)
            return "URGENT : Traiter en priorite les clients critiques (SLA3).";
        return "Accelerer les distributions ou reapprovisionner la ressource.";
    }
    else
    {
        if (a->priorite == 1)
            return "URGENT : Verifier cette allocation massive (> 50% du stock).";
        return "Mettre en veille les ressources sous-utilisees.";
    }
}

Alerte *rechercherAlerteABR(Alerte *racine, int id)
{
    Alerte *g;
    if (racine == NULL)
        return NULL;
    if (racine->id == id)
        return racine;

    g = rechercherAlerteABR(racine->left, id);
    if (g != NULL)
        return g;

    return rechercherAlerteABR(racine->right, id);
}

Alerte *insererAlerteABR(Alerte *racine, Alerte *nouvelle)
{
    if (nouvelle == NULL)
        return racine;
    if (racine == NULL)
        return nouvelle;

    if (nouvelle->priorite < racine->priorite ||
       (nouvelle->priorite == racine->priorite && nouvelle->id < racine->id))
    {
        racine->left = insererAlerteABR(racine->left, nouvelle);
    }
    else if (nouvelle->priorite > racine->priorite ||
            (nouvelle->priorite == racine->priorite && nouvelle->id > racine->id))
    {
        racine->right = insererAlerteABR(racine->right, nouvelle);
    }
    else
    {
        free(nouvelle);
    }

    return racine;
}

Alerte *minimumAlerteABR(Alerte *racine)
{
    while (racine != NULL && racine->left != NULL)
        racine = racine->left;
    return racine;
}

Alerte *supprimerAlerteABR(Alerte *racine, int priorite, int id)
{
    Alerte *tmp;
    if (racine == NULL)
        return NULL;

    if (priorite < racine->priorite || (priorite == racine->priorite && id < racine->id))
    {
        racine->left = supprimerAlerteABR(racine->left, priorite, id);
    }
    else if (priorite > racine->priorite || (priorite == racine->priorite && id > racine->id))
    {
        racine->right = supprimerAlerteABR(racine->right, priorite, id);
    }
    else
    {
        if (racine->left == NULL)
        {
            tmp = racine->right;
            free(racine);
            return tmp;
        }
        if (racine->right == NULL)
        {
            tmp = racine->left;
            free(racine);
            return tmp;
        }

        tmp = minimumAlerteABR(racine->right);
        racine->id = tmp->id;
        racine->type = tmp->type;
        strcpy(racine->cible, tmp->cible);
        racine->valeur = tmp->valeur;
        racine->evolution = tmp->evolution;
        racine->prediction = tmp->prediction;
        racine->priorite = tmp->priorite;
        racine->right = supprimerAlerteABR(racine->right, tmp->priorite, tmp->id);
    }
    return racine;
}

void creerAlerteAuto(int type, const char *cible, float val, float evo)
{
    static int autoId = 1000;
    Alerte *a;

    while (rechercherAlerteABR(racineAlertes, autoId) != NULL)
        autoId++;

    a = (Alerte *)malloc(sizeof(Alerte));
    if (a == NULL)
        return;

    a->id = autoId++;
    a->type = type;
    strcpy(a->cible, cible);
    a->valeur = val;
    a->evolution = evo;
    a->left = NULL;
    a->right = NULL;

    calculerPredictionEtPriorite(a);

    if (a->priorite <= 2)
    {
        racineAlertes = insererAlerteABR(racineAlertes, a);
        sauvegarderAlertes();
        printf("\n[ALERTE P%d] %s (Val: %.1f)\n", a->priorite, a->cible, (double)a->valeur);
        printf("Recommandation : %s\n", genererRecommandation(a));
    }
    else
    {
        free(a);
    }
}

void declencherAlerteRessource(int idRessource)
{
    int pos = rechercherRessource(idRessource);
    float taux;

    if (pos == -1)
        return;

    creerAlerteAuto(1, ressources[pos].nom,
                    ressources[pos].quantiteDisponible,
                    ressources[pos].quantiteTotale);

    taux = tauxUtilisation(idRessource);
    if (ressources[pos].quantiteTotale > 0 && taux > 0.0f && taux < 10.0f)
    {
        creerAlerteAuto(6, ressources[pos].nom, taux, 10.0f);
    }
}

void declencherAlerteDemande(Demande d)
{
    int nb = nombreDemandes();
    int pos = rechercherRessource(d.idRessource);

    if (nb >= 4)
        creerAlerteAuto(5, "File_Demandes", (float)nb, 4.0f);

    if (pos != -1 && d.quantite > ressources[pos].quantiteDisponible)
        creerAlerteAuto(5, ressources[pos].nom, d.quantite, -1.0f);
}

void declencherAlerteDistribution(int idRessource, float qte, int annulation)
{
    int pos = rechercherRessource(idRessource);
    float ratio;

    if (pos == -1)
        return;

    if (annulation == 1)
    {
        creerAlerteAuto(6, "Annulation_Distribution", qte, 0.0f);
    }
    else if (ressources[pos].quantiteTotale > 0)
    {
        ratio = (qte / ressources[pos].quantiteTotale) * 100.0f;
        if (ratio >= 50.0f)
            creerAlerteAuto(6, ressources[pos].nom, ratio, 50.0f);
    }

    declencherAlerteRessource(idRessource);
}

void scannerToutLeSysteme(void)
{
    int i;
    NoeudFile *p = fileDemandes.tete;

    if (nombreClients() == 0)
        creerAlerteAuto(5, "Aucun_Client", 5.0f, 1.0f);

    for (i = 0; i < nbRessources; i++)
        declencherAlerteRessource(ressources[i].id);

    while (p != NULL)
    {
        declencherAlerteDemande(p->info);
        p = p->suivant;
    }

    printf("Scan complet du Data Center termine !\n");
}

void afficherAlertesABR(Alerte *racine)
{
    if (racine == NULL)
        return;

    afficherAlertesABR(racine->left);
    printf("\n--------------------------------------------------\n");
    printf("[P%d] ID#%d | Type %d | Cible : %s | Val : %.1f | Pred : %.1f\n",
           racine->priorite, racine->id, racine->type,
           racine->cible, (double)racine->valeur, (double)racine->prediction);
    printf("Recommandation : %s\n", genererRecommandation(racine));
    afficherAlertesABR(racine->right);
}

void sauvegarderNoeudsAlertes(Alerte *racine, FILE *f)
{
    if (racine == NULL)
        return;

    fprintf(f, "%d;%d;%s;%.2f;%.2f;%.2f;%d\n",
            racine->id, racine->type, racine->cible,
            (double)racine->valeur, (double)racine->evolution,
            (double)racine->prediction, racine->priorite);

    sauvegarderNoeudsAlertes(racine->left, f);
    sauvegarderNoeudsAlertes(racine->right, f);
}

void sauvegarderAlertes(void)
{
    FILE *f = fopen("alerte.txt", "w");
    if (f == NULL)
        return;

    sauvegarderNoeudsAlertes(racineAlertes, f);
    fclose(f);
}

void chargerAlertes(void)
{
    FILE *f = fopen("alerte.txt", "r");
    Alerte temp;
    Alerte *nouveau;

    if (f == NULL)
        return;

    while (fscanf(f, "%d;%d;%49[^;];%f;%f;%f;%d",
                  &temp.id, &temp.type, temp.cible,
                  &temp.valeur, &temp.evolution,
                  &temp.prediction, &temp.priorite) == 7)
    {
        nouveau = (Alerte *)malloc(sizeof(Alerte));
        if (nouveau != NULL)
        {
            *nouveau = temp;
            nouveau->left = NULL;
            nouveau->right = NULL;
            racineAlertes = insererAlerteABR(racineAlertes, nouveau);
        }
    }

    fclose(f);
    printf("Alertes chargees avec succes !\n");
}

void menuAlertes(void)
{
    int choix = -1;
    int id;
    Alerte *a;
    Alerte *res;

    do
    {
        printf("\n====================================\n");
        printf("      GESTION DES ALERTES (ABR)     \n");
        printf("====================================\n");
        printf("1. Afficher les alertes et recommandations\n");
        printf("2. Scanner tout le Data Center\n");
        printf("3. Ajouter une alerte capteur\n");
        printf("4. Supprimer une alerte resolue\n");
        printf("0. Retour au menu principal\n");

        printf("\nVotre choix : ");
        lireEntier(&choix);

        switch (choix)
        {
            case 1:
                if (racineAlertes == NULL)
                    printf("Aucune alerte active.\n");
                else
                    afficherAlertesABR(racineAlertes);
                break;

            case 2:
                scannerToutLeSysteme();
                break;

            case 3:
                a = (Alerte *)malloc(sizeof(Alerte));
                if (a == NULL)
                    break;

                printf("ID Alerte : ");
                lireEntier(&a->id);

                if (rechercherAlerteABR(racineAlertes, a->id) != NULL)
                {
                    printf("ID deja existant !\n");
                    free(a);
                    break;
                }

                printf("Type (1:Stock, 2:Temp, 3:Energie, 4:Reseau) : ");
                lireEntier(&a->type);

                printf("Cible (ex: Rack_A1) : ");
                lireTexte(a->cible, sizeof(a->cible));

                printf("Valeur actuelle : ");
                lireReel(&a->valeur);

                printf("Evolution : ");
                lireReel(&a->evolution);

                a->left = NULL;
                a->right = NULL;

                calculerPredictionEtPriorite(a);
                racineAlertes = insererAlerteABR(racineAlertes, a);
                sauvegarderAlertes();

                printf("Alerte ajoutee (Priorite P%d) !\n", a->priorite);
                printf("Recommandation : %s\n", genererRecommandation(a));
                break;

            case 4:
                printf("ID de l'alerte a supprimer : ");
                lireEntier(&id);
                res = rechercherAlerteABR(racineAlertes, id);
                if (res != NULL)
                {
                    racineAlertes = supprimerAlerteABR(racineAlertes, res->priorite, id);
                    sauvegarderAlertes();
                    printf("Alerte supprimee !\n");
                }
                else
                {
                    printf("Alerte introuvable.\n");
                }
                break;

            case 0:
                printf("Retour au menu principal...\n");
                break;

            default:
                printf("Choix invalide !\n");
        }
    } while (choix != 0);
}