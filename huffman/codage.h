/* codage.h : compression (codage + sauvegarde dans des fichiers) */
#ifndef CODAGE_H
#define CODAGE_H

#include <stddef.h>
#include "fichier.h"

/* Sauvegarde la table des codes : une ligne "code_ASCII code_binaire".
   Retourne 1 si OK, 0 sinon. */
int sauvegarderCodes(const char *nomFichier, char *codes[TAILLE_ALPHABET]);

/* Remplace chaque caractère du texte par son code, regroupe les bits
   par paquets de 8 (octets) et sauvegarde le résultat.
   Format du fichier : 4 octets = nombre de bits utiles (big-endian),
   puis les octets de données. Retourne 1 si OK, 0 sinon. */
int encoderTexte(const unsigned char *texte, size_t taille,
                 char *codes[TAILLE_ALPHABET], const char *nomSortie);

/* Chaîne complète de compression : lecture, fréquences, tas, arbre,
   codes, sauvegarde. Retourne 1 si OK, 0 sinon. */
int compresserFichier(const char *nomEntree, const char *nomCodes,
                      const char *nomCompresse, int verbeux);

#endif
