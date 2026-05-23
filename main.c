#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Codes couleurs ANSI pour simuler une interface graphique (GUI)
#define RAZ "\033[0m"
#define ROUGE "\033[1;31m"
#define VERT "\033[1;32m"
#define JAUNE "\033[1;33m"
#define BLEU "\033[1;34m"
#define MAUVE "\033[1;35m"
#define CYAN "\033[1;36m"
#define BLANC_BG "\033[47m\033[30m"
#define ROUGE_BG "\033[41m\033[37m"

// Structure de données de l'application SAVEY
typedef struct {
char nom[50];
float bourses;
float salaire;
float loyer;
float alimentation;
float transports;
float variables;
float objectifEpargne;
} ProfilBudget;

// Fonction pour nettoyer l'écran et simuler un rafraîchissement d'application
void effacerEcran() {
#ifdef _WIN32
system("cls");
#else
system("clear");
#endif
}

// Dessine la barre supérieure (Header) de la GUI
void dessinerHeader(ProfilBudget p) {
printf(BLANC_BG "========================================================================\n" RAZ);
printf(BLANC_BG " SAVEY $ | L'application de gestion de budget étudiante épurée \n" RAZ);
printf(BLANC_BG "========================================================================\n" RAZ);
if (strlen(p.nom) > 0) {
printf(CYAN " Étudiant connecté : %s \n" RAZ, p.nom);
}
printf("------------------------------------------------------------------------\n");
}

// Dessine le graphique de répartition (Alternative robuste au camembert en texte)
void dessinerGraphique(ProfilBudget p, float totalRevenus, float reste) {
if (totalRevenus <= 0) return;

printf(MAUVE "\n [ GRAPHIQUE VISUEL DE RÉPARTITION DES DÉPENSES ]\n" RAZ);

float items[5] = { p.loyer, p.alimentation, p.transports, p.variables, reste > 0 ? reste : 0 };
char *noms[5] = { "Loyer ", "Alimentation", "Transports ", "Variables ", "Reste à vivre" };
char *couleurs[5] = { ROUGE, JAUNE, BLEU, MAUVE, VERT };

for (int i = 0; i < 5; i++) {
float pourcentage = (items[i] / totalRevenus) * 100.0f;
int barres = (int)(pourcentage / 2); // 1 bloc magique = 2%

printf("%s : %3.1f%% [", noms[i], pourcentage);
printf("%s", couleurs[i]);
for (int j = 0; j < 30; j++) {
if (j < barres) printf("█");
else printf("░");
}
printf(RAZ "]\n");
}
printf("------------------------------------------------------------------------\n");
}

int main() {
// Profil pré-rempli par défaut pour éviter de tout taper à chaque Run en ligne
ProfilBudget p = { "Alexandre", 450.0f, 600.0f, 400.0f, 180.0f, 50.0f, 416.0f, 100.0f };
int choix = -1;

while (choix != 0) {
effacerEcran();
dessinerHeader(p);

// --- CALCULS COMPTABLES ---
float totalRevenus = p.bourses + p.salaire;
float totalDepenses = p.loyer + p.alimentation + p.transports + p.variables;
float resteAVivre = totalRevenus - totalDepenses;

// --- PANNEAU DE CONTRÔLE (GUI SIMULÉ) ---
printf(CYAN " [ COMPTE ET REVENUS ] [ DÉPENSES FIXES & VARIABLES ]\n" RAZ);
printf(" Bourses/Aides : %6.2f € Loyer (Charges inc) : %6.2f €\n", p.bourses, p.loyer);
printf(" Salaire/Job : %6.2f € Alimentation : %6.2f €\n", p.salaire, p.alimentation);
printf(" Transports : %6.2f €\n", p.transports);
printf(" -------------------- Variables (Sorties) : %6.2f €\n", p.variables);
printf(" TOTAL REVENUS : " VERT "%6.2f €" RAZ " TOTAL DÉPENSES : " ROUGE "%6.2f €\n" RAZ, totalRevenus, totalDepenses);
printf("------------------------------------------------------------------------\n");

// --- ZONE DE SÉCURITÉ / NOTIFICATIONS (< 5€) ---
if (resteAVivre < 5.0f) {
printf(ROUGE_BG " ! ALERTE FLASH ! SOLDE DANGEREUSEMENT BAS : %.2f € (Moins de 5€) " RAZ "\n", resteAVivre);
} else {
printf(" Reste disponible : " VERT "%.2f €" RAZ " | Objectif d'épargne ciblé : " JAUNE "%.2f €" RAZ "\n", resteAVivre, p.objectifEpargne);
if (resteAVivre >= p.objectifEpargne) {
printf(VERT " -> Félicitations ! Votre objectif d'épargne est sécurisé pour ce mois.\n" RAZ);
} else {
printf(JAUNE " -> Attention, vous piochez dans votre réserve d'épargne de %.2f €.\n" RAZ, p.objectifEpargne - resteAVivre);
}
}
printf("------------------------------------------------------------------------\n");

// Injection automatique du mode graphique
dessinerGraphique(p, totalRevenus, resteAVivre);

// --- MENU INTERACTIF CLI/GUI ---
printf(CYAN " [ ACTIONS DISPONIBLES ]\n" RAZ);
printf(" " JAUNE "1." RAZ " Modifier mon profil / Saisir mes ressources de départ\n");
printf(" " JAUNE "2." RAZ " Ajouter une dépense variable instantanée (Courses, shopping...)\n");
printf(" " JAUNE "3." RAZ " Enregistrer une rentrée d'argent imprévue\n");
printf(" " ROUGE "0. Quitter l'application SAVEY\n" RAZ);
printf("\n Saisissez une option ou un montant : ");

scanf("%d", &choix);

// --- ACTIONS ---
if (choix == 1) {
effacerEcran();
dessinerHeader(p);
printf(CYAN " [ CONFIGURATION DU PROFIL ]\n" RAZ);
printf(" Votre prénom : "); scanf("%49s", p.nom);
printf(" Montant des bourses : "); scanf("%f", &p.bourses);
printf(" Montant du salaire : "); scanf("%f", &p.salaire);
printf(" Montant du loyer : "); scanf("%f", &p.loyer);
printf(" Budget Alimentation : "); scanf("%f", &p.alimentation);
printf(" Frais de transport : "); scanf("%f", &p.transports);
printf(" Objectif d'épargne idéal : "); scanf("%f", &p.objectifEpargne);
p.variables = 0; // Reset des dépenses courantes
}
else if (choix == 2) {
float depense;
printf("\n Entrez le montant de la dépense (€) : ");
scanf("%f", &depense);
if (depense > 0) p.variables += depense;
}
else if (choix == 3) {
float gain;
printf("\n Entrez le montant du virement reçu (€) : ");
scanf("%f", &gain);
if (gain > 0) p.salaire += gain;
}
}

effacerEcran();
printf("\n " VERT "Fermeture sécurisée de SAVEY. À bientôt !" RAZ "\n\n");
return 0;
}