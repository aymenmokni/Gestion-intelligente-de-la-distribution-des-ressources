#ifndef GESTION_H
#define GESTION_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct
{
    int id;
    char nom[50];
    char unite[20];
    float quantiteTotale;
    float quantiteUtilisee;
    float quantiteDisponible;
} Ressource;

typedef struct
{
    int id;
    char nom[50];
    char prenom[50];
    int age;
    char adresse[100];
    char telephone[20];
    char typeAide[50];
} Beneficiaire;

typedef struct Noeud
{
    Beneficiaire info;
    struct Noeud *suivant;
} Noeud;

typedef struct
{
    int id;
    int idBeneficiaire;
    int idRessource;
    float quantite;
    char statut[20];
} Demande;

typedef struct NoeudFile
{
    Demande info;
    struct NoeudFile *suivant;
} NoeudFile;

typedef struct
{
    NoeudFile *tete;
    NoeudFile *queue;
} FileDemandes;

typedef struct
{
    int id;
    int idDemande;
    int idBeneficiaire;
    int idRessource;
    float quantite;
} Distribution;

typedef struct
{
    Distribution elements[MAX];
    int sommet;
} PileDistributions;

typedef struct Alerte
{
    int id;
    int type;
    char cible[50];
    float valeur;
    float evolution;
    float prediction;
    int priorite;
    struct Alerte *left;
    struct Alerte *right;
} Alerte;

typedef struct
{
    Demande demande;
    int scorePriorite;
} DemandePrioritaire;

typedef struct
{
    DemandePrioritaire tas[MAX];
    int taille;
} FilePrioriteGreenDC;

typedef struct
{
    int id;
    int idDonneur;
    int idReceveur;
    int idRessource;
    float quantiteEchangee;
    float economieRealisee;
} EchangeRessource;

extern Ressource ressources[MAX];
extern int nbRessources;
extern Noeud *teteBeneficiaires;
extern FileDemandes fileDemandes;
extern PileDistributions pileDistributions;
extern Alerte *racineAlertes;

void lireEntier(int *n);
void lireReel(float *n);
void lireTexte(char texte[], int taille);

int rechercherRessource(int id);
void ajouterRessource(void);
void afficherRessources(void);
void rechercherUneRessource(void);
void modifierRessource(void);
void supprimerRessource(void);
void verifierDisponibilite(void);
float calculerQuantiteTotale(void);
void sauvegarderRessources(void);
void chargerRessources(void);
void menuRessources(void);

Noeud *rechercherBeneficiaire(int id);
void ajouterBeneficiaire(void);
void afficherBeneficiaires(void);
void rechercherEtAfficherBeneficiaire(void);
void modifierBeneficiaire(void);
void supprimerBeneficiaire(void);
void sauvegarderBeneficiaires(void);
void chargerBeneficiaires(void);
void menuBeneficiaires(void);

void initialiserFile(void);
int estFileVide(void);
void enfiler(Demande d);
int defiler(Demande *d);
NoeudFile *rechercherDemande(int id);
void ajouterDemande(void);
void afficherDemandes(void);
void rechercherUneDemande(void);
void traiterDemande(void);
void premiereDemande(void);
void sauvegarderDemandes(void);
void chargerDemandes(void);
void menuDemandes(void);

void initialiserPile(void);
int estPileVide(void);
int estPilePleine(void);
int empiler(Distribution d);
int depiler(Distribution *d);
int consulterSommet(Distribution *d);
void afficherDistributions(void);
void effectuerDistribution(void);
void annulerDerniereDistribution(void);
void sauvegarderPile(void);
void chargerPile(void);
void menuDistributions(void);

int nombreRessources(void);
int nombreClients(void);
int nombreDemandes(void);
int nombreDistributions(void);
float tauxUtilisation(int id);
void afficherStatistiques(void);
void afficherDisponibilites(void);
void sauvegarderStatistiques(void);
void menuStatistiques(void);

void calculerPredictionEtPriorite(Alerte *a);
const char *genererRecommandation(Alerte *a);
Alerte *rechercherAlerteABR(Alerte *racine, int id);
Alerte *insererAlerteABR(Alerte *racine, Alerte *nouvelle);
Alerte *supprimerAlerteABR(Alerte *racine, int priorite, int id);
void declencherAlerteRessource(int idRessource);
void declencherAlerteDemande(Demande d);
void declencherAlerteDistribution(int idRessource, float qte, int annulation);
void scannerToutLeSysteme(void);
void afficherAlertesABR(Alerte *racine);
void sauvegarderAlertes(void);
void chargerAlertes(void);
void menuAlertes(void);

void auditEfficaciteGreenDC(void);
void arbitrerDemandesUrgentes(void);
void menuOptimisationGreenDC(void);

void sauvegarderEchanges(void);
void chargerEchanges(void);
void executerEchangeIntelligent(void);
void simulerTrocEntreClients(void);
void afficherHistoriqueEchanges(void);
void menuEchangeRessources(void);

void menuPrincipal(void);

#endif