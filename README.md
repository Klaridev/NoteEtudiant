# CalculeNoteEtudiant

Application console **C** (Windows) de gestion et de calcul des notes d'étudiants. Ce projet a été réalisé dans le cadre d'un travail de groupe (GROUPE 01).

## Fonctionnalités

- ✅ Saisie d'un étudiant (nom, prénom, niveau, filière) et de ses notes avec coefficients
- ✅ Calcul automatique de la **moyenne pondérée**
- ✅ Attribution d'une **mention** selon la moyenne obtenue
- ✅ Modification de notes d'un étudiant existant
- ✅ Suppression de notes
- ✅ Suppression d'un étudiant
- ✅ Listing de tous les étudiants enregistrés
- ✅ Interface en français avec couleurs dans la console

## Mentions attribuées

| Moyenne      | Mention        |
|--------------|----------------|
| >= 19,5      | Très honorable |
| >= 18,0      | Honorable      |
| >= 16,0      | Très bien      |
| >= 14,0      | Bien           |
| >= 12,0      | Assez bien     |
| >= 10,0      | Passable       |
| < 10,0       | Non admis      |

## Aperçu

![Capture 1](Capture/Capture101.PNG)
![Capture 2](Capture/Capture102.PNG)
![Capture 3](Capture/Capture103.PNG)
![Capture 4](Capture/Capture104.PNG)
![Capture 5](Capture/Capture105.PNG)
![Capture 6](Capture/Capture106.PNG)

## Compilation

Le projet utilise **Code::Blocks** avec le compilateur **GCC** (MinGW).

### Avec Code::Blocks
1. Ouvrir le fichier `NouvrauNote/NouvrauNote.cbp`
2. Construire et exécuter le projet (F9)

### Avec GCC en ligne de commande
```bash
cd NouvrauNote
gcc main.c -o NouvrauNote.exe
./NouvrauNote.exe
```

## Utilisation

Au lancement, le programme affiche le menu principal :

```
====== Gestion des Notes ======
1. Entrer un etudiant et ses notes
2. Modifier des notes pour un etudiant
3. Lister tous les etudiants
4. Supprimer des notes pour un etudiant
5. Supprimer un etudiant et ses informations
0. Quitter
================================
```

Entrez simplement le chiffre correspondant à l'action souhaitée.

## Structure du projet

```
NoteEtudiant/
├── NouvrauNote/
│   ├── main.c                  # Code source principal
│   ├── NouvrauNote.cbp         # Fichier de projet Code::Blocks
│   ├── bin/                    # Binaires compilés
│   └── obj/                    # Objets de compilation
└── Capture/                    # Captures d'écran du programme
```

## Contraintes techniques

- **Plateforme** : Windows uniquement (utilisation de l'API `windows.h` pour les couleurs de console)
- **Capacité** : maximum 100 étudiants et 50 notes par étudiant
- **Saisie** : les notes et coefficients sont saisis manuellement

## Auteur

GROUPE 01 — Projet pédagogique en langage C.
