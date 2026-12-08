/* fichier.h : lecture du fichier source et calcul des fréquences */
#ifndef FICHIER_H
#define FICHIER_H

#include <stddef.h>

#define TAILLE_ALPHABET 256

/* Lit tout le fichier dans un tableau alloué dynamiquement.
   *taille reçoit le nombre d'octets lus. Retourne NULL en cas d'erreur
   (le tableau doit être libéré avec free). */
unsigned char *lireFichier(const char *nomFichier, size_t *taille);

/* Remplit freq[256] avec le nombre d'occurrences de chaque caractère. */
void calculerFrequences(const unsigned char *texte, size_t taille,
                        unsigned long freq[TAILLE_ALPHABET]);

/* Retourne le nombre de caractères distincts (freq > 0). */
int compterSymboles(const unsigned long freq[TAILLE_ALPHABET]);

/* Affiche l'alphabet et les fréquences. */
void afficherFrequences(const unsigned long freq[TAILLE_ALPHABET]);

#endif
