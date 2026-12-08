/* huffman.h : construction de l'arbre de Huffman et génération des codes */
#ifndef HUFFMAN_H
#define HUFFMAN_H

#include "noeud.h"
#include "tasmin.h"
#include "fichier.h"

/* Crée un tas-min contenant une feuille par caractère de fréquence > 0
   puis le construit (construireTasMin). NULL si aucun symbole. */
TasMin *initialiserTasMin(const unsigned long freq[TAILLE_ALPHABET]);

/* Fonction principale de construction de l'arbre :
   tant que le tas a plus d'un noeud, on extrait les deux plus petits,
   on crée leur père et on le réinsère. Retourne la racine. */
Noeud *construireArbreHuffman(TasMin *tas);

/* Remplit codes[c] (chaîne de '0' et '1' allouée) pour chaque feuille.
   Les cases sans caractère valent NULL. Cas particulier : un seul
   caractère distinct => son code est "0". */
void genererCodes(const Noeud *racine, char *codes[TAILLE_ALPHABET]);

/* Affiche la table des codes. */
void imprimerCodes(char *codes[TAILLE_ALPHABET], const unsigned long freq[TAILLE_ALPHABET]);

/* Libère la table des codes. */
void libererCodes(char *codes[TAILLE_ALPHABET]);

/* Longueur moyenne pondérée : somme(freq * longueur du code) en bits. */
unsigned long coutTotalBits(char *codes[TAILLE_ALPHABET], const unsigned long freq[TAILLE_ALPHABET]);

#endif
