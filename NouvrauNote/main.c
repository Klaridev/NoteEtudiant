#include <stdio.h>
#include <string.h>
#include <windows.h>

#define MAX_ETUDIANTS 100
#define MAX_NOTES 50

typedef struct {
    char nom[50];
    char prenom[50];
    char niveau[20];
    char filiere[50];
    float notes[MAX_NOTES];
    int coefficients[MAX_NOTES];
    int nb_notes;
} Etudiant;

Etudiant etudiants[MAX_ETUDIANTS];
int nb_etudiants = 0;

// Prototypes des fonctions
void entrerEtudiant();
void modifierNotes();
void listerEtudiants();
void supprimerNotes();
void supprimerEtudiant();
float calculerMoyenne(Etudiant e);
const char* obtenirMention(float moyenne);
void afficherMenu();

// Fonction principale
int main() {

printf("\t\tGROUPE 01\n");
printf("\t\t+--------+------+\n");
printf("\t\t|Codage  |  08  | \n");
printf("\t\t|--------+------|\n");
printf("\t\t|Codage  |  63  |\n");
printf("\t\t|--------+------|\n");
printf("\t\t|Codage  |  64  |\n");
printf("\t\t+--------+------+\n");



    int choix;
   afficherMenu();
    do {

        printf("Entrez votre choix : ");
        if (scanf("%d", &choix) != 1) {
            setColor(4);
            printf("Entrer invalide ! Veuillez reessayer.\n");
            setColor(7);
            while (getchar() != '\n');
            continue;
        }

        getchar(); // Consommer le caractère '\n'
        switch (choix) {
            case 1:
                entrerEtudiant();
                break;
            case 2:
                modifierNotes();
                break;
            case 3:
                listerEtudiants();
                break;
            case 4:
                supprimerNotes();
                break;
            case 5:
                supprimerEtudiant();
                break;
            case 0:
                printf("Au revoir !\n");
                break;
            default:
                setColor(4);
                printf("Choix invalide. Veuillez reessayer.\n");
                setColor(7);
        }
    } while (choix != 0);

    return 0;
}

// Affiche le menu principal
void afficherMenu() {
    printf("\n====== Gestion des Notes ======\n");
    printf("1. Entrer un etudiant et ses notes\n");
    printf("2. Modifier des notes pour un etudiant\n");
    printf("3. Lister tous les etudiants\n");
    printf("4. Supprimer des notes pour un etudiant\n");
    printf("5. Supprimer un etudiant et ses informations\n");
    printf("0. Quitter\n");
    printf("================================\n");
}

// Entrer un étudiant et ses notes avec coefficients
void entrerEtudiant() {
    if (nb_etudiants >= MAX_ETUDIANTS) {
        printf("Capacite maximale atteinte.\n");
        return;
    }

    Etudiant e;
    printf("Nom : ");
    fgets(e.nom, sizeof(e.nom), stdin);
    e.nom[strcspn(e.nom, "\n")] = '\0'; // Supprimer le '\n'

    printf("Prenom : ");
    fgets(e.prenom, sizeof(e.prenom), stdin);
    e.prenom[strcspn(e.prenom, "\n")] = '\0';

    printf("Niveau : ");
    fgets(e.niveau, sizeof(e.niveau), stdin);
    e.niveau[strcspn(e.niveau, "\n")] = '\0';

    printf("Filiere : ");
    fgets(e.filiere, sizeof(e.filiere), stdin);
    e.filiere[strcspn(e.filiere, "\n")] = '\0';

    printf("Combien de notes a entrer (max %d) ? ", MAX_NOTES);
    if (scanf("%d", &e.nb_notes) != 1 || e.nb_notes <= 0 || e.nb_notes > MAX_NOTES) {
        printf("Nombre de notes invalide. Retour au menu principal.\n");
        while (getchar() != '\n');
        return;
    }
    getchar(); // Consommer le '\n'

    for (int i = 0; i < e.nb_notes; i++) {
        setColor(i+11);
        printf("Note %d : ", i + 1);
        scanf("%f", &e.notes[i]);
        printf("Coefficient de note %d : ", i + 1);
        scanf("%d", &e.coefficients[i]);
        printf("\n");
    }

     setColor(7);
    float moyenne = calculerMoyenne(e);

    // Affichage des résultats
    printf("\n===== Resultats pour %s %s =====\n", e.prenom, e.nom);
    printf("\n\t+--------+----------+-------------+\n");
    printf("\t|Matiere |   Note   | Coefficient |\n");
    printf("\t|--------+----------+-------------|\n");
    for (int i = 0; i < e.nb_notes; i++) {
    printf("\t|   %d    | %.2f    |      %d      |\n",i+1 ,e.notes[i], e.coefficients[i]);
    printf("\t+--------+----------+-------------+\n");
    }
    printf("\nMoyenne : %.2f\n", moyenne);

    if (moyenne >= 10.0) {
        setColor(2);
        printf("Felicitations %s ! Vous etes admis.\n", e.prenom);
         setColor(7);
        printf("Mention obtenue : %s\n", obtenirMention(moyenne));
    } else {
        setColor(4);
        printf("Desole %s, vous n'etes pas admis.\n", e.prenom);
         setColor(7);
    }

    etudiants[nb_etudiants++] = e;
}

// Modifier ou ajouter des notes pour un étudiant existant
void modifierNotes() {
    char nom[50];
    printf("Entrez le nom de l'etudiant a modifier : ");
    fgets(nom, sizeof(nom), stdin);
    nom[strcspn(nom, "\n")] = '\0';

    for (int i = 0; i < nb_etudiants; i++) {
        if (strcmp(etudiants[i].nom, nom) == 0) {
            printf("Combien de notes supplementaires/modifiees ? ");
            int nb_modifications;
            if (scanf("%d", &nb_modifications) != 1 || nb_modifications <= 0) {
                printf("Entree invalide. Retour au menu principal.\n");
                while (getchar() != '\n');
                return;
            }

            setColor(11);
            printf("La position de note est -1 [ex: note 1 --> position 0\n");
            setColor(7);
            for (int j = 0; j < nb_modifications; j++) {
                int index;

                printf("Enterr position de la note a modifier (0-%d) : ", etudiants[i].nb_notes-1);
                if (scanf("%d", &index) != 1 || index < 0 || index >= etudiants[i].nb_notes) {
                    printf("Position invalide !\n");
                    continue;
                }

                printf("Nouvelle note : ");
                scanf("%f", &etudiants[i].notes[index]);
                printf("Nouveau coefficient : ");
                scanf("%d", &etudiants[i].coefficients[index]);
            }

            // Affichage des notes mises à jour
            printf("\n===== Notes mises a jour pour %s %s =====\n", etudiants[i].prenom, etudiants[i].nom);
            printf("\n\t+--------+----------+-------------+\n");
            printf("\t|Matiere  | Note     | Coefficient |\n");
            printf("\t|---------|----------|-------------|\n");
            for (int j = 0; j < etudiants[i].nb_notes; j++) {
            printf("\t|   %d    | %.2f     |      %d      |\n",j+1, etudiants[i].notes[j], etudiants[i].coefficients[j]);
            }
            printf("\t+--------+----------+-------------+\n");

            // Calculer et afficher les résultats mis à jour
            float nouvelle_moyenne = calculerMoyenne(etudiants[i]);
            printf("\nNouvelle moyenne : %.2f\n", nouvelle_moyenne);
            if (nouvelle_moyenne >= 10.0) {
                printf("Felicitations %s ! Vous etes admis.\n", etudiants[i].prenom);
                printf("Mention obtenue : %s\n", obtenirMention(nouvelle_moyenne));
            } else {
                printf("Desole %s, vous n'etes pas admis.\n", etudiants[i].prenom);
            }

            return;
        }
    }

    printf("Etudiant non trouve.\n");
}

// Lister tous les étudiants
void listerEtudiants() {

    if (nb_etudiants == 0) {
        printf("Aucun etudiant enregistre.\n");
        return;
    }

    for (int i = 0; i < nb_etudiants; i++) {
        printf("Nom et prenom : %s %s\n Niveau : %s\n Filiere : %s\n",
        etudiants[i].nom, etudiants[i].prenom, etudiants[i].niveau, etudiants[i].filiere);
        printf("\n");
    }
}

// Supprimer des notes pour un étudiant
void supprimerNotes() {
    char nom[50];
    printf("Entrez le nom de l'Etudiant : ");
    fgets(nom, sizeof(nom), stdin);
    nom[strcspn(nom, "\n")] = '\0';

    for (int i = 0; i < nb_etudiants; i++) {
        if (strcmp(etudiants[i].nom, nom) == 0) {
            printf("Combien de notes a supprimer ? ");
            int nb_supprimer;
            scanf("%d", &nb_supprimer);

            for (int j = 0; j < nb_supprimer; j++) {
                int index;
                printf("Index de la note a supprimer (0-%d) : ", etudiants[i].nb_notes - 1);
                scanf("%d", &index);

                if (index < 0 || index >= etudiants[i].nb_notes) {
                    printf("Index invalide !\n");
                    continue;
                }

                for (int k = index; k < etudiants[i].nb_notes - 1; k++) {
                    etudiants[i].notes[k] = etudiants[i].notes[k + 1];
                    etudiants[i].coefficients[k] = etudiants[i].coefficients[k + 1];
                }
                etudiants[i].nb_notes--;
            }
            printf("Notes supprimees avec succes !\n");
            // Affichage des notes mises à jour
            printf("\n===== Notes mises a jour pour %s %s =====\n", etudiants[i].prenom, etudiants[i].nom);
            printf("\n\t+--------+----------+-------------+\n");
            printf("\t|Matiere  | Note     | Coefficient |\n");
            printf("\t|---------|----------|-------------|\n");
            for (int s = 0; s < etudiants[i].nb_notes; s++) {
            printf("\t|   %d    | %.2f     |      %d      |\n",s+1, etudiants[i].notes[s], etudiants[i].coefficients[s]);
            }
            printf("\t+--------+----------+-------------+\n");
            return;
        }
    }

    printf("Etudiant non trouve.\n");
}

// Supprimer un étudiant et ses informations
void supprimerEtudiant() {
    char nom[50];
    printf("Entrez le nom de l'etudiant a supprimer : ");
    fgets(nom, sizeof(nom), stdin);
    nom[strcspn(nom, "\n")] = '\0';

    for (int i = 0; i < nb_etudiants; i++) {
        if (strcmp(etudiants[i].nom, nom) == 0) {
            for (int j = i; j < nb_etudiants - 1; j++) {
                etudiants[j] = etudiants[j + 1];
            }
            nb_etudiants--;
            printf("Etudiant supprime avec succes !\n");
            return;
        }
    }

    printf("Etudiant non trouve.\n");
}

// Calcul de la moyenne
float calculerMoyenne(Etudiant e) {
    float somme_notes = 0;
    int somme_coefficients = 0;
    for (int i = 0; i < e.nb_notes; i++) {
        somme_notes += e.notes[i] * e.coefficients[i];
        somme_coefficients += e.coefficients[i];
    }
    return somme_coefficients == 0 ? 0 : somme_notes / somme_coefficients;
}

// Obtenir la mention en fonction de la moyenne
const char* obtenirMention(float moyenne) {
     if (moyenne >= 19.5) {
        return "Tres honorable";
    } else if (moyenne >= 18.0) {
        return "Honorable";
    } else if (moyenne >= 16.0) {
        return "Tres bien";
    } else if (moyenne >= 14.0) {
        return "Bien";
    } else if (moyenne >= 12.0) {
        return "Assez bien";
    } else if (moyenne >= 10.0) {
        return "Passable";
    } else {
        return "Non admis";
    }
}

//Fonction pour changer la couleur de texte.
void setColor(int color){
  HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
  SetConsoleTextAttribute(hConsole, color);
}

