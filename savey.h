#ifndef SAVEY_H
#define SAVEY_H

#define MAX_NOM 50

// Structure pour regrouper les dépenses
typedef struct {
float loyer;
float transports;
float alimentation;
float abonnements;
float variables; // Somme des petites dépenses saisies au quotidien
} Depenses;

// Structure pour regrouper les revenus
typedef struct {
float bourses;
float salaire;
float autres; // Somme des rentrées d'argent ponctuelles
} Revenus;

// Structure principale globale du Budget pour l'étudiant
typedef struct {
char nomEtudiant[MAX_NOM];
Revenus rev;
Depenses dep;
float objectifEpargne;
} Budget;

// Prototypes des fonctions principales du projet
void afficherLogo();
void afficherMenu();
void inscrireEtudiant(Budget *b);
void ajouterRevenus(Budget *b);
void ajouterDepenses(Budget *b);
float calculBudget(Budget *b);
void predictionFinMois(Budget *b);
void afficherAlerte(Budget *b);
void afficherCamembert(Budget *b);

// Fonctions de sauvegarde et de chargement automatique
void sauvegarderDonnees(Budget *b);
int chargerDonnees(Budget *b);

#endif // SAVEY_H