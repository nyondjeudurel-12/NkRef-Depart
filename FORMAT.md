# Format des fichiers NkRef (.nkref)

## 1. Présentation

Le format `.nkref` permet d'enregistrer une planche de références complète dans un seul fichier.

Il utilise la signature `NKRF`. La version actuelle du format est la version 1.

Les images sont embarquées directement dans le fichier sous forme d'octets. Le programme n'a donc pas besoin de retrouver les fichiers images d'origine lors du chargement.

## 2. Organisation générale

Les données sont écrites dans l'ordre suivant :

| Élément | Type | Description |
|---|---|---|
| Signature | 4 octets | `N`, `K`, `R`, `F` |
| Version | uint32 | Version du format : 1 |
| Centre X | float32 | Position horizontale de la vue |
| Centre Y | float32 | Position verticale de la vue |
| Zoom | float32 | Niveau de zoom |
| Thème sombre | uint8 | 1 si activé, 0 sinon |
| Grille | uint8 | 0 si affichée, 1 si masquée |
| Réserve | 2 octets | Octets réservés |
| Nombre d'images | uint32 | Nombre d'images de la planche |

Les nombres sont écrits sous leur représentation binaire native. Sur l'environnement Windows x86-64 utilisé pour le projet, cela correspond à l'ordre little-endian.

## 3. Données des images

Chaque image contient les informations suivantes :

| Élément | Type | Description |
|---|---|---|
| Position X | float32 | Position horizontale |
| Position Y | float32 | Position verticale |
| Échelle | float32 | Taille relative |
| Rotation | float32 | Angle de rotation en degrés |
| Opacité | float32 | Niveau d'opacité |
| Miroir horizontal | uint8 | Activation du miroir horizontal |
| Miroir vertical | uint8 | Activation du miroir vertical |
| Réserve | 2 octets | Octets réservés |
| Largeur | uint32 | Largeur affichée |
| Hauteur | uint32 | Hauteur affichée |
| Taille source | uint32 | Nombre d'octets de l'image |
| Données source | octets | Contenu original de l'image |

Les données sources peuvent notamment correspondre à une image PNG ou JPEG.

## 4. Données des dessins

Après les images, le fichier contient le nombre de traits.

Chaque trait contient :

| Élément | Type | Description |
|---|---|---|
| Rouge | uint8 | Composante rouge |
| Vert | uint8 | Composante verte |
| Bleu | uint8 | Composante bleue |
| Alpha | uint8 | Transparence |
| Épaisseur | float32 | Épaisseur du trait dans le monde |
| Nombre de points | uint32 | Nombre de points du trait |
| Points | float32 | Coordonnées X et Y de chaque point |

Chaque point est enregistré avec deux valeurs `float32`.

## 5. Compatibilité

La version actuelle du programme accepte uniquement les fichiers dont la version est égale à 1.

Les fichiers portant une autre version sont refusés.

La grille utilise un octet qui était réservé dans les premières sauvegardes v1 :
- Valeur 0 : grille affichée.
- Valeur 1 : grille masquée.

Cette utilisation permet de conserver le comportement des anciennes sauvegardes v1 dont cet octet était initialisé à zéro.

Les deux autres octets de réserve restent ignorés lors du chargement.

## 6. Vérifications au chargement

Le programme vérifie notamment :
- La présence de la signature `NKRF`.
- La version du format.
- La disponibilité des données nécessaires à chaque lecture.
- La limite de 100 000 images.
- La limite de 1 000 000 de traits.
- La disponibilité des octets de chaque image.
- La disponibilité des coordonnées de chaque trait.

Un fichier tronqué ou contenant une signature ou une version invalide est refusé.

## 7. Déterminisme

Pour une même planche et les mêmes données sources, la sérialisation produit les mêmes octets dans le même environnement.

Ce comportement est vérifié par le test automatique de sérialisation.
