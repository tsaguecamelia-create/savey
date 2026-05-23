#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "savey.h"

// Affiche le logo épuré en ASCII Art
void afficherLogo() {
printf("\\n");
printf(" ===================================\\n");
printf(" $$$$$$\\ $$$$$$\\ $$\\ $$\\ $$$$$$$\\ \\n");
printf(" $$ __$$\\$$ __$$\\ $$| $$ |$$ __$$\\ \\n");
printf(" $$/ \\__|$$ / $$ |$$| $$ |$$| $$ |\\n");
printf(" \\$$$$$$\\ $$$$$$$$|\\$$\\ $$ |$$$$$$$ |\\n");
printf(" \\____$$\\ $$ __$$ | \\$$\\$$ /$$ __$$< \\n");
printf(" $$\\ $$|$$ | $$ | \\$$$ / $$ | $$ |\\n");
printf(" \\$$$$$$ |$$ | $$ | \\$ / $$| $$ |\\n");
printf(" \\______/ \\__| \\__| \\_/ \\__| \\__|\\n");
printf(" ===================================\\n");
printf(" SAVEY - L'application budget étudiante\\n");
printf(" ===================================\\n\\n");
}

// Affiche les options disponibles du menu
void afficherMenu() {
printf("--- MENU PRINCIPAL ---\\n");
printf("1. Voir mon profil et mon budget global\\n");
printf("2. Ajouter une rentrée d'argent ponctuelle (Revenus)\\n");
printf("3. Ajouter une dépense quotidienne (Dépenses)\\n");
printf("4. Visualiser la répartition du budget (Camembert ASCII)\\n");
printf("5. Voir la prédiction de fin de mois\\n");
printf("6. Réinitialiser mon profil\\n");
printf("0. Quitter et sauvegarder\\n");
printf("----------------------\\n");
printf("Votre choix : ");
}

// Inscription initiale de l'étudiant
void inscrireEtudiant(Budget *b) {
printf("=== INSCRIPTION À SAVEY ===\\n");
printf("Entrez votre prénom / nom : ");
scanf("%49s", b->nomEtudiant);

printf("\\n--- Saisie de vos ressources fixes mensuelles ---\\n");
printf("Montant de vos bourses / aides : ");
scanf("%f", &b->rev.bourses);
printf("Montant de votre salaire (si applicable) : ");
scanf("%f", &b->rev.salaire);
b->rev.autres = 0;

printf("\\n--- Saisie de vos dépenses fixes mensuelles ---\\n");
printf("Montant de votre loyer (charges comprises) : ");
scanf("%f", &b->dep.loyer);
printf("Frais de transports mensuels : ");
scanf("%f", &b->dep.transports);
printf("Budget alimentation estimé : ");
scanf("%f", &b->dep.alimentation);
printf("Abonnements (Téléphone, Internet, Netflix, etc.) : ");
scanf("%f", &b->dep.abonnements);
b->dep.variables = 0;

printf("\\n--- Objectif d'Épargne ---\\n");
printf("Combien souhaitez-vous économiser ce mois-ci ? : ");
scanf("%f", &b->objectifEpargne);

sauvegarderDonnees(b);
printf("\\nFélicitations %s, votre profil SAVEY a été configuré !\\n\\n", b->nomEtudiant);
}

// Ajouter des revenus ponctuels
void ajouterRevenus(Budget *b) {
float montant;
printf("\\nSaisir un revenu ponctuel : ");
scanf("%f", &montant);
if (montant > 0) {
b->rev.autres += montant;
printf("Montant de %.2f euros ajouté !\\n\\n", montant);
sauvegarderDonnees(b);
} else {
printf("Montant invalide.\\n\\n");
}
}

// Ajouter des dépenses variables
void ajouterDepenses(Budget *b) {
float montant;
printf("\\nSaisir une dépense quotidienne : ");
scanf("%f", &montant);
if (montant > 0) {
b->dep.variables += montant;
printf("Montant de %.2f euros déduit de votre budget !\\n\\n", montant);
sauvegarderDonnees(b);
} else {
printf("Montant invalide.\\n\\n");
}
}

// Calcule le reste à vivre actuel
float calculBudget(Budget *b) {
float totalRevenus = b->rev.bourses + b->rev.salaire + b->rev.autres;
float totalDepenses = b->dep.loyer + b->dep.transports + b->dep.alimentation + b->dep.abonnements + b->dep.variables;
return totalRevenus - totalDepenses;
}

// Alerte automatique si solde inférieur à 5 euros
void afficherAlerte(Budget *b) {
float reste = calculBudget(b);
if (reste < 5.0f) {
printf("\\n !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\\n");
printf(" ! ALERTE FLASH : Votre solde est de %.2f euros !\\n", reste);
printf(" ! Attention, vous avez moins de 5.00 euros ! !\\n");
printf(" !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\\n\\n");
}
}

// Visualisation graphique dynamique adaptée au terminal (Barres de répartition proportionnelles)
void afficherCamembert(Budget *b) {
float totalRevenus = b->rev.bourses + b->rev.salaire + b->rev.autres;
if (totalRevenus == 0) {
printf("Aucun revenu saisi, répartition impossible.\\n\\n");
return;
}

float pLoyer = (b->dep.loyer / totalRevenus) * 100;
float pAlim = (b->dep.alimentation / totalRevenus) * 100;
float pFixes = ((b->dep.transports + b->dep.abonnements) / totalRevenus) * 100;
float pVariables = (b->dep.variables / totalRevenus) * 100;
float pReste = (calculBudget(b) / totalRevenus) * 100;

printf("\\n=== RÉPARTITION DE VOS REVENUS (CAMEMBERT TEXTUEL) ===\\n\\n");

printf("Loyer [%-20s] %.1f%%\\n", "####################" + (20 - (int)(pLoyer/5) > 0 ? 20 - (int)(pLoyer/5) : 0), pLoyer);
printf("Alimentation [%-20s] %.1f%%\\n", "####################" + (20 - (int)(pAlim/5) > 0 ? 20 - (int)(pAlim/5) : 0), pAlim);
printf("Autres Fixes [%-20s] %.1f%%\\n", "####################" + (20 - (int)(pFixes/5) > 0 ? 20 - (int)(pFixes/5) : 0), pFixes);
printf("Dépenses Var. [%-20s] %.1f%%\\n", "####################" + (20 - (int)(pVariables/5) > 0 ? 20 - (int)(pVariables/5) : 0), pVariables);
if (pReste > 0) {
printf("Reste à vivre [%-20s] %.1f%%\\n", "====================" + (20 - (int)(pReste/5) > 0 ? 20 - (int)(pReste/5) : 0), pReste);
} else {
printf("Reste à vivre [DÉFICITAIRE ] %.1f%%\\n", pReste);
}
printf("\\n======================================================\\n\\n");
}

// Prédiction budgétaire basée sur l'objectif d'épargne
void predictionFinMois(Budget *b) {
float reste = calculBudget(b);
printf("\\n=== PRÉDICTION DE FIN DE MOIS ===\\n");
printf("Votre reste à vivre actuel est de : %.2f euros.\\n", reste);
printf("Votre objectif d'épargne est de : %.2f euros.\\n", b->objectifEpargne);

float marge = reste - b->objectifEpargne;
if (marge > 0) {
printf("-> Super ! Vous êtes dans les temps pour économiser vos %.2f euros.\\n", b->objectifEpargne);
printf("-> Il vous reste encore %.2f euros de marge de manoeuvre.\\n\\n", marge);
} else {
printf("-> ATTENTION : Vous êtes en retard de %.2f euros sur votre objectif d'épargne.\\n", -marge);
printf("-> Restreignez vos dépenses variables sur les prochains jours.\\n\\n");
}
}

// Sauvegarde persistante (Fichier .dat)
void sauvegarderDonnees(Budget *b) {
FILE *f = fopen("savey_data.dat", "wb");
if (f != NULL) {
fwrite(b, sizeof(Budget), 1, f);
fclose(f);
}
}

// Chargement automatique au lancement
int chargerDonnees(Budget *b) {
FILE *f = fopen("savey_data.dat", "rb");
if (f != NULL) {
fread(b, sizeof(Budget), 1, f);
fclose(f);
return 1;
}
return 0;
}