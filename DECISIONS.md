## Décision 1 — Utilisation du dépôt de départ officiel

**Date :** 6 décembre 2026

**Problème :**
Le projet doit être développé à partir du dépôt NkRef-Depart fourni par l'enseignant.

**Options envisagées :**
- Travailler directement sur le dépôt de départ.
- Créer un fork personnel du dépôt de départ.

**Choix :**
Créer un fork personnel sur GitHub.

**Raison :**
Le fork permet de travailler sur notre propre dépôt tout en conservant le lien avec le projet de départ.

**Conséquence :**
Le dépôt distant origin pointe désormais vers notre fork.


## Décision 2 — Travail sur des branches séparées

**Date :** 8 décembre 2026

**Problème :**
Les deux membres doivent pouvoir développer leurs fonctionnalités sans écraser les modifications de l'autre.

**Options envisagées :**
- Travailler directement tous les deux sur la même branche.
- Utiliser une branche Git distincte pour chaque membre.

**Choix :**
Utiliser une branche distincte pour chaque membre. La branche actuelle de la personne 2 est `feature/personne-2`.

**Raison :**
Cette organisation permet de séparer les développements, de tester les modifications et de les relire avant leur intégration.

**Conséquence :**
Chaque membre doit effectuer ses modifications et ses tests sur sa propre branche. Les intégrations devront être vérifiées avant leur fusion.
