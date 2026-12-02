/* =====================================================
   gui.c : interface graphique GTK4 (remplace main.c)
   Les structures, les fichiers .txt et les fonctions de
   recherche / sauvegarde / chargement restent ceux du projet.
   ===================================================== */
#include <gtk/gtk.h>
#include <stdarg.h>
#include "gestion.h"

/* variables definies dans echange.c mais absentes de gestion.h */
extern EchangeRessource historiqueEchanges[MAX];
extern int nbEchanges;

/* ---------- widgets globaux ---------- */
static GtkWidget *notebook, *status;
static GtkWidget *tv_res, *tv_cli, *tv_dem, *tv_dis, *tv_sta, *tv_ale, *tv_ech;
static GtkWidget *fr[5];  /* ressources : id nom unite totale utilisee   */
static GtkWidget *fc[7];  /* clients    : id nom prenom age adresse tel SLA */
static GtkWidget *fd[4];  /* demandes   : id client ressource quantite   */
static GtkWidget *fa[5];  /* alertes    : id type cible valeur evolution */
static GtkWidget *fe[4];  /* echange    : donneur receveur ressource qte */
static GtkWidget *fs[1];  /* alertes    : id a supprimer                 */

/* =====================================================
   OUTILS
   ===================================================== */
static void say(const char *fmt, ...)
{
    va_list ap;
    char *m;
    va_start(ap, fmt);
    m = g_strdup_vprintf(fmt, ap);
    va_end(ap);
    gtk_label_set_text(GTK_LABEL(status), m);
    g_free(m);
}

static const char *txt(GtkWidget *e) { return gtk_editable_get_text(GTK_EDITABLE(e)); }
static void put(GtkWidget *e, const char *s) { gtk_editable_set_text(GTK_EDITABLE(e), s); }

static int read_int(GtkWidget *e, int *out)
{
    char *end;
    long v = strtol(txt(e), &end, 10);
    if (end == txt(e)) return 0;
    while (*end == ' ') end++;
    if (*end != '\0') return 0;
    *out = (int)v;
    return 1;
}

static int read_float(GtkWidget *e, float *out)
{
    char buf[64], *end;
    char *c;
    g_strlcpy(buf, txt(e), sizeof buf);
    for (c = buf; *c; c++) if (*c == ',') *c = '.';
    *out = strtof(buf, &end);
    if (end == buf) return 0;
    while (*end == ' ') end++;
    return *end == '\0';
}

static void put_int(GtkWidget *e, int v)     { char b[32]; snprintf(b, sizeof b, "%d", v);   put(e, b); }
static void put_float(GtkWidget *e, float v) { char b[32]; snprintf(b, sizeof b, "%.2f", (double)v); put(e, b); }

static void set_tv(GtkWidget *tv, GString *s)
{
    gtk_text_buffer_set_text(gtk_text_view_get_buffer(GTK_TEXT_VIEW(tv)), s->str, -1);
    g_string_free(s, TRUE);
}

/* =====================================================
   AFFICHAGE (equivalent des fonctions afficherXXX)
   ===================================================== */
static void refresh_res(void)
{
    int i;
    GString *s = g_string_new("");
    g_string_append_printf(s, "%-5s %-20s %-12s %-12s %-12s %-12s\n",
                           "ID", "Nom", "Unite", "Totale", "Utilisee", "Disponible");
    for (i = 0; i < nbRessources; i++)
        g_string_append_printf(s, "%-5d %-20s %-12s %-12.2f %-12.2f %-12.2f\n",
            ressources[i].id, ressources[i].nom, ressources[i].unite,
            (double)ressources[i].quantiteTotale, (double)ressources[i].quantiteUtilisee,
            (double)ressources[i].quantiteDisponible);
    if (nbRessources == 0) g_string_append(s, "\nAucune ressource disponible.\n");
    set_tv(tv_res, s);
}

static void refresh_cli(void)
{
    Noeud *p = teteBeneficiaires;
    GString *s = g_string_new("");
    g_string_append_printf(s, "%-6s %-15s %-15s %-6s %-20s %-15s %-18s\n",
                           "ID", "Nom", "Prenom", "Age", "Adresse", "Telephone", "Niveau SLA");
    while (p != NULL)
    {
        g_string_append_printf(s, "%-6d %-15s %-15s %-6d %-20s %-15s %-18s\n",
            p->info.id, p->info.nom, p->info.prenom, p->info.age,
            p->info.adresse, p->info.telephone, p->info.typeAide);
        p = p->suivant;
    }
    if (teteBeneficiaires == NULL) g_string_append(s, "\nAucun client disponible.\n");
    set_tv(tv_cli, s);
}

static void refresh_dem(void)
{
    NoeudFile *p = fileDemandes.tete;
    GString *s = g_string_new("");
    g_string_append_printf(s, "%-8s %-12s %-14s %-12s %-20s\n",
                           "ID", "ID Client", "ID Ressource", "Quantite", "Statut");
    while (p != NULL)
    {
        g_string_append_printf(s, "%-8d %-12d %-14d %-12.2f %-20s\n",
            p->info.id, p->info.idBeneficiaire, p->info.idRessource,
            (double)p->info.quantite, p->info.statut);
        p = p->suivant;
    }
    if (estFileVide()) g_string_append(s, "\nAucune demande en attente.\n");
    set_tv(tv_dem, s);
}

static void refresh_dis(void)
{
    int i;
    GString *s = g_string_new("");
    g_string_append_printf(s, "%-8s %-12s %-12s %-14s %-12s\n",
                           "ID", "ID Demande", "ID Client", "ID Ressource", "Quantite");
    for (i = pileDistributions.sommet; i >= 0; i--)
        g_string_append_printf(s, "%-8d %-12d %-12d %-14d %-12.2f\n",
            pileDistributions.elements[i].id, pileDistributions.elements[i].idDemande,
            pileDistributions.elements[i].idBeneficiaire, pileDistributions.elements[i].idRessource,
            (double)pileDistributions.elements[i].quantite);
    if (estPileVide()) g_string_append(s, "\nAucune distribution disponible.\n");
    set_tv(tv_dis, s);
}

static void refresh_sta(void)
{
    int i;
    GString *s = g_string_new("");
    g_string_append_printf(s, "Nombre de ressources : %d\nNombre de clients : %d\n"
                              "Demandes en attente : %d\nDistributions enregistrees : %d\n",
        nombreRessources(), nombreClients(), nombreDemandes(), nombreDistributions());
    g_string_append_printf(s, "\n%-20s %-12s %-12s %-12s %-12s\n",
                           "Ressource", "Totale", "Utilisee", "Disponible", "Taux %");
    for (i = 0; i < nbRessources; i++)
        g_string_append_printf(s, "%-20s %-12.2f %-12.2f %-12.2f %-12.2f\n",
            ressources[i].nom, (double)ressources[i].quantiteTotale,
            (double)ressources[i].quantiteUtilisee, (double)ressources[i].quantiteDisponible,
            (double)tauxUtilisation(ressources[i].id));
    set_tv(tv_sta, s);
}

static void alertes_str(GString *s, Alerte *r)
{
    if (r == NULL) return;
    alertes_str(s, r->left);
    g_string_append_printf(s, "[P%d] ID#%d | Type %d | Cible : %s | Val : %.1f | Pred : %.1f\n    -> %s\n\n",
        r->priorite, r->id, r->type, r->cible, (double)r->valeur,
        (double)r->prediction, genererRecommandation(r));
    alertes_str(s, r->right);
}

static void refresh_ale(void)
{
    GString *s = g_string_new("");
    if (racineAlertes == NULL) g_string_append(s, "Aucune alerte active.\n");
    else alertes_str(s, racineAlertes);
    set_tv(tv_ale, s);
}

static void refresh_ech(void)
{
    int i;
    GString *s = g_string_new("");
    g_string_append_printf(s, "%-6s %-10s %-10s %-12s %-12s %-12s\n",
                           "ID", "Donneur", "Receveur", "Ressource", "Quantite", "Economie");
    for (i = 0; i < nbEchanges; i++)
        g_string_append_printf(s, "%-6d %-10d %-10d %-12d %-12.2f %-12.2f\n",
            historiqueEchanges[i].id, historiqueEchanges[i].idDonneur,
            historiqueEchanges[i].idReceveur, historiqueEchanges[i].idRessource,
            (double)historiqueEchanges[i].quantiteEchangee,
            (double)historiqueEchanges[i].economieRealisee);
    if (nbEchanges == 0) g_string_append(s, "\nAucun echange enregistre.\n");
    set_tv(tv_ech, s);
}

static void refresh_all(void)
{
    refresh_res(); refresh_cli(); refresh_dem(); refresh_dis();
    refresh_sta(); refresh_ale(); refresh_ech();
}

static void on_refresh(GtkButton *b, gpointer d) { refresh_all(); say("Affichage actualise."); }

/* =====================================================
   RESSOURCES
   ===================================================== */
static void res_add(GtkButton *b, gpointer d)
{
    Ressource r;
    int id;
    float t, u;

    if (nbRessources >= MAX) { say("Erreur : le tableau est plein !"); return; }
    if (!read_int(fr[0], &id) || id <= 0) { say("Erreur : ID invalide !"); return; }
    if (rechercherRessource(id) != -1) { say("Erreur : cet ID existe deja !"); return; }
    if (txt(fr[1])[0] == '\0') { say("Erreur : le nom est vide !"); return; }
    if (!read_float(fr[3], &t) || !read_float(fr[4], &u)) { say("Erreur : quantites non numeriques !"); return; }
    if (t < 0 || u < 0 || u > t) { say("Erreur : quantites invalides !"); return; }

    r.id = id;
    g_strlcpy(r.nom, txt(fr[1]), sizeof r.nom);
    g_strlcpy(r.unite, txt(fr[2]), sizeof r.unite);
    r.quantiteTotale = t;
    r.quantiteUtilisee = u;
    r.quantiteDisponible = t - u;

    ressources[nbRessources++] = r;
    sauvegarderRessources();
    declencherAlerteRessource(r.id);
    refresh_all();
    say("Ressource ajoutee avec succes !");
}

static void res_find(GtkButton *b, gpointer d)
{
    int id, pos;
    if (!read_int(fr[0], &id)) { say("Erreur : entrez un ID valide."); return; }
    pos = rechercherRessource(id);
    if (pos == -1) { say("Ressource introuvable !"); return; }
    put(fr[1], ressources[pos].nom);
    put(fr[2], ressources[pos].unite);
    put_float(fr[3], ressources[pos].quantiteTotale);
    put_float(fr[4], ressources[pos].quantiteUtilisee);
    say("Ressource trouvee (disponible : %.2f %s).",
        (double)ressources[pos].quantiteDisponible, ressources[pos].unite);
}

static void res_mod(GtkButton *b, gpointer d)
{
    int id, pos;
    float t, u;
    if (!read_int(fr[0], &id)) { say("Erreur : ID invalide."); return; }
    pos = rechercherRessource(id);
    if (pos == -1) { say("Ressource introuvable !"); return; }
    if (!read_float(fr[3], &t) || !read_float(fr[4], &u)) { say("Erreur : quantites non numeriques !"); return; }
    if (t < 0 || u < 0 || u > t) { say("Erreur : quantites invalides !"); return; }

    g_strlcpy(ressources[pos].nom, txt(fr[1]), sizeof ressources[pos].nom);
    g_strlcpy(ressources[pos].unite, txt(fr[2]), sizeof ressources[pos].unite);
    ressources[pos].quantiteTotale = t;
    ressources[pos].quantiteUtilisee = u;
    ressources[pos].quantiteDisponible = t - u;

    sauvegarderRessources();
    declencherAlerteRessource(id);
    refresh_all();
    say("Ressource modifiee avec succes !");
}

static void res_del(GtkButton *b, gpointer d)
{
    int id, pos, i;
    if (!read_int(fr[0], &id)) { say("Erreur : ID invalide."); return; }
    pos = rechercherRessource(id);
    if (pos == -1) { say("Ressource introuvable !"); return; }
    for (i = pos; i < nbRessources - 1; i++) ressources[i] = ressources[i + 1];
    nbRessources--;
    sauvegarderRessources();
    refresh_all();
    say("Ressource supprimee avec succes !");
}

/* =====================================================
   CLIENTS
   ===================================================== */
static void cli_add(GtkButton *b, gpointer d)
{
    Beneficiaire be;
    Noeud *nv, *p;
    int id, age;

    if (!read_int(fc[0], &id) || id <= 0 || rechercherBeneficiaire(id) != NULL)
    { say("Erreur : ID invalide ou deja existant !"); return; }
    if (!read_int(fc[3], &age) || age < 0) { say("Erreur : age invalide !"); return; }

    be.id = id;
    be.age = age;
    g_strlcpy(be.nom, txt(fc[1]), sizeof be.nom);
    g_strlcpy(be.prenom, txt(fc[2]), sizeof be.prenom);
    g_strlcpy(be.adresse, txt(fc[4]), sizeof be.adresse);
    g_strlcpy(be.telephone, txt(fc[5]), sizeof be.telephone);
    g_strlcpy(be.typeAide, txt(fc[6]), sizeof be.typeAide);

    nv = (Noeud *)malloc(sizeof(Noeud));
    if (nv == NULL) { say("Erreur allocation memoire !"); return; }
    nv->info = be;
    nv->suivant = NULL;

    if (teteBeneficiaires == NULL) teteBeneficiaires = nv;
    else
    {
        p = teteBeneficiaires;
        while (p->suivant != NULL) p = p->suivant;
        p->suivant = nv;
    }
    sauvegarderBeneficiaires();
    refresh_all();
    say("Client ajoute avec succes !");
}

static void cli_find(GtkButton *b, gpointer d)
{
    int id;
    Noeud *p;
    if (!read_int(fc[0], &id)) { say("Erreur : ID invalide."); return; }
    p = rechercherBeneficiaire(id);
    if (p == NULL) { say("Client introuvable !"); return; }
    put(fc[1], p->info.nom);
    put(fc[2], p->info.prenom);
    put_int(fc[3], p->info.age);
    put(fc[4], p->info.adresse);
    put(fc[5], p->info.telephone);
    put(fc[6], p->info.typeAide);
    say("Client trouve.");
}

static void cli_mod(GtkButton *b, gpointer d)
{
    int id, age;
    Noeud *p;
    if (!read_int(fc[0], &id)) { say("Erreur : ID invalide."); return; }
    p = rechercherBeneficiaire(id);
    if (p == NULL) { say("Client introuvable !"); return; }
    if (!read_int(fc[3], &age) || age < 0) { say("Erreur : age invalide !"); return; }

    p->info.age = age;
    g_strlcpy(p->info.nom, txt(fc[1]), sizeof p->info.nom);
    g_strlcpy(p->info.prenom, txt(fc[2]), sizeof p->info.prenom);
    g_strlcpy(p->info.adresse, txt(fc[4]), sizeof p->info.adresse);
    g_strlcpy(p->info.telephone, txt(fc[5]), sizeof p->info.telephone);
    g_strlcpy(p->info.typeAide, txt(fc[6]), sizeof p->info.typeAide);

    sauvegarderBeneficiaires();
    refresh_all();
    say("Client modifie avec succes !");
}

static void cli_del(GtkButton *b, gpointer d)
{
    int id;
    Noeud *p, *prec = NULL;
    if (!read_int(fc[0], &id)) { say("Erreur : ID invalide."); return; }
    p = teteBeneficiaires;
    while (p != NULL && p->info.id != id) { prec = p; p = p->suivant; }
    if (p == NULL) { say("Client introuvable !"); return; }
    if (prec == NULL) teteBeneficiaires = p->suivant;
    else prec->suivant = p->suivant;
    free(p);
    sauvegarderBeneficiaires();
    refresh_all();
    say("Client supprime avec succes !");
}

/* =====================================================
   DEMANDES (file FIFO)
   ===================================================== */
static void dem_add(GtkButton *b, gpointer d)
{
    Demande dm;
    if (!read_int(fd[0], &dm.id) || dm.id <= 0) { say("Erreur : ID invalide !"); return; }
    if (rechercherDemande(dm.id) != NULL) { say("Erreur : cette demande existe deja !"); return; }
    if (!read_int(fd[1], &dm.idBeneficiaire) || rechercherBeneficiaire(dm.idBeneficiaire) == NULL)
    { say("Erreur : client introuvable !"); return; }
    if (!read_int(fd[2], &dm.idRessource) || rechercherRessource(dm.idRessource) == -1)
    { say("Erreur : ressource introuvable !"); return; }
    if (!read_float(fd[3], &dm.quantite) || dm.quantite <= 0) { say("Erreur : quantite invalide !"); return; }

    strcpy(dm.statut, "En attente");
    enfiler(dm);
    sauvegarderDemandes();
    refresh_all();
    say("Demande ajoutee dans la file FIFO !");
}

static void dem_process(GtkButton *b, gpointer d)
{
    Demande dm;
    if (!defiler(&dm)) { say("La file est vide !"); return; }
    sauvegarderDemandes();
    refresh_all();
    say("Demande #%d retiree de la file (client %d, ressource %d, qte %.2f).",
        dm.id, dm.idBeneficiaire, dm.idRessource, (double)dm.quantite);
}

static void dem_first(GtkButton *b, gpointer d)
{
    Demande dm;
    if (estFileVide()) { say("La file est vide !"); return; }
    dm = fileDemandes.tete->info;
    say("Premiere demande : #%d | client %d | ressource %d | qte %.2f | %s",
        dm.id, dm.idBeneficiaire, dm.idRessource, (double)dm.quantite, dm.statut);
}

/* =====================================================
   DISTRIBUTIONS (pile LIFO)
   ===================================== */
static void dis_do(GtkButton *b, gpointer d)
{
    Demande dm;
    Distribution dist;
    int pos, i, maxId = 0;

    if (estFileVide()) { say("Aucune demande en attente !"); return; }
    if (estPilePleine()) { say("La pile des distributions est pleine !"); return; }

    dm = fileDemandes.tete->info;
    pos = rechercherRessource(dm.idRessource);
    if (pos == -1) { say("Ressource introuvable !"); return; }
    if (dm.quantite <= 0 || dm.quantite > ressources[pos].quantiteDisponible)
    {
        say("Quantite insuffisante : demandee %.2f, disponible %.2f",
            (double)dm.quantite, (double)ressources[pos].quantiteDisponible);
        return;
    }

    for (i = 0; i <= pileDistributions.sommet; i++)
        if (pileDistributions.elements[i].id > maxId) maxId = pileDistributions.elements[i].id;

    dist.id = maxId + 1;
    dist.idDemande = dm.id;
    dist.idBeneficiaire = dm.idBeneficiaire;
    dist.idRessource = dm.idRessource;
    dist.quantite = dm.quantite;

    if (!empiler(dist)) return;
    if (!defiler(&dm)) { depiler(&dist); say("Erreur lors du traitement de la demande !"); return; }

    ressources[pos].quantiteUtilisee += dm.quantite;
    ressources[pos].quantiteDisponible -= dm.quantite;

    sauvegarderRessources();
    sauvegarderDemandes();
    sauvegarderPile();
    declencherAlerteRessource(dist.idRessource);
    refresh_all();
    say("Distribution #%d effectuee : %.2f %s de %s au client %d.",
        dist.id, (double)dist.quantite, ressources[pos].unite,
        ressources[pos].nom, dist.idBeneficiaire);
}

static void dis_cancel(GtkButton *b, gpointer d)
{
    Distribution dist;
    int pos;

    if (!consulterSommet(&dist)) { say("Aucune distribution a annuler !"); return; }
    pos = rechercherRessource(dist.idRessource);
    if (pos == -1) { say("Ressource introuvable ! Annulation impossible."); return; }
    if (ressources[pos].quantiteUtilisee < dist.quantite) { say("Erreur : quantite utilisee incoherente !"); return; }
    if (!depiler(&dist)) return;

    ressources[pos].quantiteUtilisee -= dist.quantite;
    ressources[pos].quantiteDisponible += dist.quantite;

    sauvegarderRessources();
    sauvegarderPile();
    refresh_all();
    say("Derniere distribution annulee ! Quantite restituee : %.2f %s",
        (double)dist.quantite, ressources[pos].unite);
}

static void dis_last(GtkButton *b, gpointer d)
{
    Distribution dist;
    if (!consulterSommet(&dist)) { say("Aucune distribution disponible !"); return; }
    say("Derniere distribution : #%d | demande %d | client %d | ressource %d | qte %.2f",
        dist.id, dist.idDemande, dist.idBeneficiaire, dist.idRessource, (double)dist.quantite);
}

/* =====================================================
   STATISTIQUES
   ===================================================== */
static void sta_save(GtkButton *b, gpointer d)
{
    sauvegarderStatistiques();
    say("Statistiques sauvegardees dans statistiques.txt");
}

/* =====================================================
   ALERTES (ABR)
   ===================================================== */
static void ale_scan(GtkButton *b, gpointer d)
{
    scannerToutLeSysteme();
    refresh_all();
    say("Scan complet du Data Center termine !");
}

static void ale_add(GtkButton *b, gpointer d)
{
    Alerte *a;
    int id, type;
    float val, evo;

    if (!read_int(fa[0], &id)) { say("Erreur : ID invalide."); return; }
    if (rechercherAlerteABR(racineAlertes, id) != NULL) { say("Erreur : ID deja existant !"); return; }
    if (!read_int(fa[1], &type)) { say("Erreur : type invalide (1 a 6)."); return; }
    if (!read_float(fa[3], &val) || !read_float(fa[4], &evo)) { say("Erreur : valeur / evolution non numeriques."); return; }

    a = (Alerte *)malloc(sizeof(Alerte));
    if (a == NULL) { say("Erreur allocation memoire !"); return; }
    a->id = id;
    a->type = type;
    g_strlcpy(a->cible, txt(fa[2]), sizeof a->cible);
    a->valeur = val;
    a->evolution = evo;
    a->left = NULL;
    a->right = NULL;

    calculerPredictionEtPriorite(a);
    racineAlertes = insererAlerteABR(racineAlertes, a);
    sauvegarderAlertes();
    refresh_all();
    say("Alerte ajoutee.");
}

static void ale_del(GtkButton *b, gpointer d)
{
    int id;
    Alerte *res;
    if (!read_int(fs[0], &id)) { say("Erreur : ID invalide."); return; }
    res = rechercherAlerteABR(racineAlertes, id);
    if (res == NULL) { say("Alerte introuvable."); return; }
    racineAlertes = supprimerAlerteABR(racineAlertes, res->priorite, id);
    sauvegarderAlertes();
    refresh_all();
    say("Alerte supprimee !");
}

/* =====================================================
   ECHANGE DE RESSOURCES
   ===================================== */
static void ech_auto(GtkButton *b, gpointer d)
{
    int avant = nbEchanges;
    executerEchangeIntelligent();
    refresh_all();
    if (nbEchanges > avant) say("%d echange(s) effectue(s).", nbEchanges - avant);
    else say("Aucun echange requis ou aucun surplus disponible.");
}

static void ech_manual(GtkButton *b, gpointer d)
{
    int donneur, receveur, idRes, i, trouve = -1, pos;
    float qte;
    EchangeRessource ech;

    if (!read_int(fe[0], &donneur) || !read_int(fe[1], &receveur) || !read_int(fe[2], &idRes))
    { say("Erreur : les IDs doivent etre des nombres."); return; }
    if (rechercherBeneficiaire(donneur) == NULL || rechercherBeneficiaire(receveur) == NULL || donneur == receveur)
    { say("Clients invalides ou identiques !"); return; }
    pos = rechercherRessource(idRes);
    if (pos == -1) { say("Ressource introuvable !"); return; }
    if (!read_float(fe[3], &qte) || qte <= 0) { say("Quantite invalide !"); return; }

    for (i = pileDistributions.sommet; i >= 0; i--)
        if (pileDistributions.elements[i].idBeneficiaire == donneur &&
            pileDistributions.elements[i].idRessource == idRes &&
            pileDistributions.elements[i].quantite >= qte)
        { trouve = i; break; }

    if (trouve == -1)
    { say("Le client #%d ne possede pas assez de %s a ceder !", donneur, ressources[pos].nom); return; }

    pileDistributions.elements[trouve].quantite -= qte;

    if (nbEchanges < MAX)
    {
        ech.id = nbEchanges + 1;
        ech.idDonneur = donneur;
        ech.idReceveur = receveur;
        ech.idRessource = idRes;
        ech.quantiteEchangee = qte;
        ech.economieRealisee = qte * 12.5f;
        historiqueEchanges[nbEchanges++] = ech;
    }
    sauvegarderPile();
    sauvegarderEchanges();
    refresh_all();
    say("Transfert de %.2f %s effectue avec succes !", (double)qte, ressources[pos].unite);
}

/* =====================================================
   CONSTRUCTION DE L'INTERFACE
   ===================================================== */
static GtkWidget *make_form(const char **labels, int n, GtkWidget **entries)
{
    int i;
    GtkWidget *grid = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grid), 6);
    gtk_grid_set_column_spacing(GTK_GRID(grid), 8);
    for (i = 0; i < n; i++)
    {
        GtkWidget *l = gtk_label_new(labels[i]);
        gtk_widget_set_halign(l, GTK_ALIGN_END);
        entries[i] = gtk_entry_new();
        gtk_widget_set_hexpand(entries[i], TRUE);
        gtk_grid_attach(GTK_GRID(grid), l, (i % 3) * 2, i / 3, 1, 1);
        gtk_grid_attach(GTK_GRID(grid), entries[i], (i % 3) * 2 + 1, i / 3, 1, 1);
    }
    return grid;
}

static GtkWidget *make_btns(const char **names, GCallback *cbs, int n)
{
    int i;
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    for (i = 0; i < n; i++)
    {
        GtkWidget *bt = gtk_button_new_with_label(names[i]);
        g_signal_connect(bt, "clicked", cbs[i], NULL);
        gtk_box_append(GTK_BOX(box), bt);
    }
    return box;
}

static void make_page(const char *title, GtkWidget *form, GtkWidget *btns, GtkWidget **tv)
{
    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    GtkWidget *sw = gtk_scrolled_window_new();
    gtk_widget_set_margin_top(vbox, 10);
    gtk_widget_set_margin_bottom(vbox, 10);
    gtk_widget_set_margin_start(vbox, 10);
    gtk_widget_set_margin_end(vbox, 10);

    if (form) gtk_box_append(GTK_BOX(vbox), form);
    if (btns) gtk_box_append(GTK_BOX(vbox), btns);

    *tv = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(*tv), FALSE);
    gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(*tv), FALSE);
    gtk_text_view_set_monospace(GTK_TEXT_VIEW(*tv), TRUE);
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(sw), *tv);
    gtk_widget_set_vexpand(sw, TRUE);
    gtk_box_append(GTK_BOX(vbox), sw);

    gtk_notebook_append_page(GTK_NOTEBOOK(notebook), vbox, gtk_label_new(title));
}

static void activate(GtkApplication *app, gpointer user_data)
{
    GtkWidget *win = gtk_application_window_new(app);
    GtkWidget *root = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);

    gtk_window_set_title(GTK_WINDOW(win), "Data Center Management System");
    gtk_window_set_default_size(GTK_WINDOW(win), 1000, 680);

    notebook = gtk_notebook_new();
    gtk_widget_set_vexpand(notebook, TRUE);
    status = gtk_label_new("Pret.");
    gtk_label_set_xalign(GTK_LABEL(status), 0.0f);
    gtk_widget_set_margin_start(status, 10);
    gtk_widget_set_margin_top(status, 6);
    gtk_widget_set_margin_bottom(status, 6);

    {   /* --- Ressources --- */
        const char *lab[] = {"ID", "Nom", "Unite", "Quantite totale", "Quantite utilisee"};
        const char *nm[] = {"Ajouter", "Modifier", "Supprimer", "Rechercher (par ID)", "Actualiser"};
        GCallback cb[] = {G_CALLBACK(res_add), G_CALLBACK(res_mod), G_CALLBACK(res_del),
                          G_CALLBACK(res_find), G_CALLBACK(on_refresh)};
        make_page("Ressources", make_form(lab, 5, fr), make_btns(nm, cb, 5), &tv_res);
    }
    {   /* --- Clients --- */
        const char *lab[] = {"ID", "Nom", "Prenom", "Age", "Adresse", "Telephone", "Niveau SLA"};
        const char *nm[] = {"Ajouter", "Modifier", "Supprimer", "Rechercher (par ID)", "Actualiser"};
        GCallback cb[] = {G_CALLBACK(cli_add), G_CALLBACK(cli_mod), G_CALLBACK(cli_del),
                          G_CALLBACK(cli_find), G_CALLBACK(on_refresh)};
        make_page("Clients", make_form(lab, 7, fc), make_btns(nm, cb, 5), &tv_cli);
    }
    {   /* --- Demandes --- */
        const char *lab[] = {"ID demande", "ID client", "ID ressource", "Quantite"};
        const char *nm[] = {"Ajouter", "Traiter la premiere", "Voir la premiere", "Actualiser"};
        GCallback cb[] = {G_CALLBACK(dem_add), G_CALLBACK(dem_process),
                          G_CALLBACK(dem_first), G_CALLBACK(on_refresh)};
        make_page("Demandes", make_form(lab, 4, fd), make_btns(nm, cb, 4), &tv_dem);
    }
    {   /* --- Distributions --- */
        const char *nm[] = {"Effectuer une distribution", "Annuler la derniere",
                            "Voir la derniere", "Actualiser"};
        GCallback cb[] = {G_CALLBACK(dis_do), G_CALLBACK(dis_cancel),
                          G_CALLBACK(dis_last), G_CALLBACK(on_refresh)};
        make_page("Distributions", NULL, make_btns(nm, cb, 4), &tv_dis);
    }
    {   /* --- Statistiques --- */
        const char *nm[] = {"Sauvegarder les statistiques", "Actualiser"};
        GCallback cb[] = {G_CALLBACK(sta_save), G_CALLBACK(on_refresh)};
        make_page("Statistiques", NULL, make_btns(nm, cb, 2), &tv_sta);
    }
    {   /* --- Alertes --- */
        const char *lab[] = {"ID alerte", "Type (1-6)", "Cible", "Valeur", "Evolution"};
        const char *lab2[] = {"ID a supprimer"};
        const char *nm[] = {"Ajouter une alerte", "Scanner le Data Center", "Actualiser"};
        GCallback cb[] = {G_CALLBACK(ale_add), G_CALLBACK(ale_scan), G_CALLBACK(on_refresh)};
        const char *nm2[] = {"Supprimer"};
        GCallback cb2[] = {G_CALLBACK(ale_del)};
        GtkWidget *form = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
        gtk_box_append(GTK_BOX(form), make_form(lab, 5, fa));
        gtk_box_append(GTK_BOX(form), make_form(lab2, 1, fs));
        gtk_box_append(GTK_BOX(form), make_btns(nm2, cb2, 1));
        make_page("Alertes", form, make_btns(nm, cb, 3), &tv_ale);
    }
    {   /* --- Echange --- */
        const char *lab[] = {"ID client donneur", "ID client receveur", "ID ressource", "Quantite"};
        const char *nm[] = {"Transferer (manuel)", "Reallocation intelligente (auto)", "Actualiser"};
        GCallback cb[] = {G_CALLBACK(ech_manual), G_CALLBACK(ech_auto), G_CALLBACK(on_refresh)};
        make_page("Echange", make_form(lab, 4, fe), make_btns(nm, cb, 3), &tv_ech);
    }

    gtk_box_append(GTK_BOX(root), notebook);
    gtk_box_append(GTK_BOX(root), status);
    gtk_window_set_child(GTK_WINDOW(win), root);

    refresh_all();
    gtk_window_present(GTK_WINDOW(win));
}

/* =====================================================
   MAIN : meme chargement / sauvegarde que l'ancien main.c
   ===================================================== */
int main(int argc, char **argv)
{
    GtkApplication *app;
    int status_code;

    initialiserFile();
    initialiserPile();
    chargerRessources();
    chargerBeneficiaires();
    chargerDemandes();
    chargerPile();
    chargerAlertes();
    chargerEchanges();

    app = gtk_application_new("tn.datacenter.gestion", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    status_code = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);

    sauvegarderRessources();
    sauvegarderBeneficiaires();
    sauvegarderDemandes();
    sauvegarderPile();
    sauvegarderAlertes();
    sauvegarderEchanges();
    sauvegarderStatistiques();

    return status_code;
}
