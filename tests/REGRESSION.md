# Tests de regression - Projet AN2-08

## 1. Objectif
Verifier que les nouvelles fonctionnalites fonctionnent sans casser les fonctions existantes de NkRef.

## 2. Environnement
- Application : NkRef
- Plateforme : Windows
- Compilation : Jenga
- Branche : main

## 3. Tests de gestion des images - Durel

| ID | Test | Resultat attendu | Statut |
|---|---|---|---|
| IMG-01 | Importer trois images | Les images sont ajoutees | A tester |
| IMG-02 | Appuyer sur F5 | Une seule image apparait | Reussi lors du test manuel |
| IMG-03 | Fleche droite | Image suivante affichee | Reussi lors du test manuel |
| IMG-04 | Fleche gauche | Image precedente affichee | Reussi lors du test manuel |
| IMG-05 | Parcourir les images | Aucune repetition avant la fin | A verifier |
| IMG-06 | Appuyer sur Echap | Planche complete restauree | Reussi lors du test manuel |

## 4. Tests du minuteur - Gabriel

| ID | Test | Resultat attendu | Statut |
|---|---|---|---|
| TIM-01 | Demarrer une seance | Minuteur demarre | Teste |
| TIM-02 | Observer le temps | Temps actualise | A verifier |
| TIM-03 | Appuyer sur P | Minuteur en pause | Reussi lors du test manuel |
| TIM-04 | Appuyer de nouveau sur P | Minuteur reprend | Reussi lors du test manuel |
| TIM-05 | Fin d'une pose | Minuteur termine la pose | Teste, mais incomplet |
| TIM-06 | Fin d'une pose | Image suivante affichee automatiquement | A corriger |
| TIM-07 | Nouvelle pose | Minuteur repart a zero | A corriger |
| TIM-08 | Derniere image | Fin automatique de la seance | A corriger |

## 5. Tests de non-regression

| ID | Test | Resultat attendu | Statut |
|---|---|---|---|
| REG-01 | Deplacer une image | Deplacement fonctionnel | A tester |
| REG-02 | Zoomer et dezoomer | Zoom fonctionnel | A tester |
| REG-03 | Enregistrer une planche | Enregistrement fonctionnel | A tester |
| REG-04 | Fermer NkRef | Fermeture normale | Reussi lors d'un test manuel |

## 6. Compilation

Commande : jenga build

Resultat : compilation reussie lors des essais precedents.

## 7. Bilan

Les statuts doivent etre actualises apres execution des tests sur la branche main.
Les fonctionnalites non verifiees ne doivent pas etre declarees reussies.
