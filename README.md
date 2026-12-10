# Compression et Décompression de Fichiers avec l'Algorithme de Huffman

Un programme de compression et de décompression de fichiers développé en **langage C**, basé sur l'algorithme de codage de Huffman.

Ce projet met en pratique les concepts fondamentaux des algorithmes et des structures de données afin de réaliser une compression sans perte (Lossless Compression).

## Présentation du Projet

Le codage de Huffman est un algorithme de compression sans perte qui attribue des codes binaires de longueur variable aux caractères selon leur fréquence d'apparition.

Les caractères les plus fréquents reçoivent des codes plus courts, tandis que les caractères les moins fréquents reçoivent des codes plus longs.

L'objectif est de réduire la taille des fichiers tout en permettant de reconstruire leur contenu original lors de la décompression.

## Fonctionnalités

- Lecture de fichiers texte et calcul des fréquences des caractères.
- Construction d'un arbre de Huffman à l'aide d'un tas minimum (Min-Heap).
- Génération des codes binaires de Huffman.
- Compression de fichiers texte.
- Sauvegarde des codes générés.
- Décompression des fichiers précédemment compressés.
- Reconstruction du texte original.
- Exécution de tests sur différents fichiers.

## Technologies et Concepts Utilisés

**Langage de programmation :**
- C

**Algorithmes et structures de données :**
- Algorithme de Huffman
- Algorithme glouton (Greedy Algorithm)
- Arbres binaires
- Tas minimum (Min-Heap)
- Allocation dynamique de mémoire

## Structure du Projet

```text
huffman-compression/
│
├── huffman/
│   ├── codage.c / codage.h
│   ├── decodage.c / decodage.h
│   ├── fichier.c / fichier.h
│   ├── huffman.c / huffman.h
│   ├── main.c
│   ├── noeud.c / noeud.h
│   ├── tasmin.c / tasmin.h
│   └── tests.c / tests.h
│
├── test/
│   ├── abracadabra.txt
│   ├── alphabet.txt
│   ├── repetitif.txt
│   └── texte.txt
│
├── huffman_dc.pdf
└── README.md
```

## Principe de Fonctionnement

Le processus de compression suit les étapes suivantes :

1. Lecture du fichier d'entrée.
2. Calcul de la fréquence d'apparition de chaque caractère.
3. Initialisation d'un tas minimum contenant les caractères.
4. Construction de l'arbre binaire de Huffman.
5. Génération d'un code binaire pour chaque caractère.
6. Encodage du texte original.
7. Sauvegarde des codes et des données compressées.

Lors de la décompression, l'arbre de Huffman est reconstruit à partir des codes sauvegardés afin de décoder les données binaires et récupérer le texte original.

## Tests

Le projet contient plusieurs fichiers de test permettant d'évaluer le comportement de l'algorithme avec différents types de textes :

- `abracadabra.txt`
- `alphabet.txt`
- `repetitif.txt`
- `texte.txt`

Ces exemples permettent de tester l'algorithme avec différentes fréquences de caractères et différentes tailles de fichiers.

## Documentation

Le rapport complet du projet est disponible dans le fichier [`huffman_dc.pdf`](huffman_dc.pdf).

Il présente les concepts théoriques, les choix d'implémentation, les algorithmes utilisés, l'analyse de complexité ainsi que les tests et les résultats obtenus.

## Auteur

**Douaa Chakir**

Étudiante en Informatique  
Université Internationale de Rabat (UIR)

Année universitaire : 2026–2027
