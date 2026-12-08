/* decodage.h : décompression */
#ifndef DECODAGE_H
#define DECODAGE_H

#include "noeud.h"

/* Reconstruit l'arbre de Huffman à partir du fichier des codes
   (chaque code binaire décrit le chemin racine -> feuille).
   Retourne la racine, ou NULL en cas d'erreur. */
Noeud *chargerArbreDepuisCodes(const char *nomCodes);

/* Décode le fichier compressé en parcourant l'arbre bit par bit
   (0 = gauche, 1 = droite, feuille => caractère puis retour à la racine). */
int decoderFichier(const Noeud *racine, const char *nomCompresse, const char *nomSortie);

/* Chaîne complète de décompression. Retourne 1 si OK, 0 sinon. */
int decompresserFichier(const char *nomCodes, const char *nomCompresse, const char *nomSortie);

#endif
