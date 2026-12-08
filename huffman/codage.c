/* codage.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "codage.h"
#include "huffman.h"

int sauvegarderCodes(const char *nomFichier, char *codes[TAILLE_ALPHABET])
{
    int i;
    FILE *f = fopen(nomFichier, "w");
    if (f == NULL)
        return 0;
    for (i = 0; i < TAILLE_ALPHABET; i++)
        if (codes[i] != NULL)
            fprintf(f, "%d %s\n", i, codes[i]);
    fclose(f);
    return 1;
}

int encoderTexte(const unsigned char *texte, size_t taille,
                 char *codes[TAILLE_ALPHABET], const char *nomSortie)
{
    FILE *f;
    size_t i, j;
    uint32_t nbBits = 0;
    unsigned char octet = 0;
    int nb = 0;

    for (i = 0; i < taille; i++)
        nbBits += (uint32_t)strlen(codes[texte[i]]);

    f = fopen(nomSortie, "wb");
    if (f == NULL)
        return 0;

    /* en-tête : nombre de bits utiles sur 4 octets */
    fputc((nbBits >> 24) & 0xFF, f);
    fputc((nbBits >> 16) & 0xFF, f);
    fputc((nbBits >> 8) & 0xFF, f);
    fputc(nbBits & 0xFF, f);

    for (i = 0; i < taille; i++) {
        const char *code = codes[texte[i]];
        for (j = 0; code[j] != '\0'; j++) {
            octet = (unsigned char)((octet << 1) | (code[j] == '1'));
            nb++;
            if (nb == 8) {
                fputc(octet, f);
                octet = 0;
                nb = 0;
            }
        }
    }
    if (nb > 0) {                       /* dernier octet incomplet */
        octet = (unsigned char)(octet << (8 - nb));
        fputc(octet, f);
    }
    fclose(f);
    return 1;
}

int compresserFichier(const char *nomEntree, const char *nomCodes,
                      const char *nomCompresse, int verbeux)
{
    size_t taille = 0;
    unsigned char *texte = lireFichier(nomEntree, &taille);
    unsigned long freq[TAILLE_ALPHABET];
    char *codes[TAILLE_ALPHABET];
    TasMin *tas;
    Noeud *racine;
    int ok = 0;

    if (texte == NULL) {
        fprintf(stderr, "Erreur : impossible de lire '%s'\n", nomEntree);
        return 0;
    }
    if (taille == 0) {
        fprintf(stderr, "Erreur : le fichier '%s' est vide\n", nomEntree);
        free(texte);
        return 0;
    }

    calculerFrequences(texte, taille, freq);
    if (verbeux)
        afficherFrequences(freq);

    tas = initialiserTasMin(freq);
    if (tas == NULL) {
        free(texte);
        return 0;
    }
    racine = construireArbreHuffman(tas);
    libererTas(tas);
    if (racine == NULL) {
        free(texte);
        return 0;
    }

    genererCodes(racine, codes);
    if (verbeux)
        imprimerCodes(codes, freq);

    if (sauvegarderCodes(nomCodes, codes) &&
        encoderTexte(texte, taille, codes, nomCompresse)) {
        unsigned long bits = coutTotalBits(codes, freq);
        unsigned long octetsCompresses = (bits + 7) / 8 + 4;
        printf("Taille originale   : %lu octets\n", (unsigned long)taille);
        printf("Taille compressee  : %lu octets (+ table des codes)\n", octetsCompresses);
        printf("Taux de compression: %.2f %%\n",
               100.0 * (1.0 - (double)octetsCompresses / (double)taille));
        printf("Fichiers crees     : %s, %s\n", nomCodes, nomCompresse);
        ok = 1;
    } else {
        fprintf(stderr, "Erreur lors de l'ecriture des fichiers\n");
    }

    libererCodes(codes);
    libererArbre(racine);
    free(texte);
    return ok;
}
