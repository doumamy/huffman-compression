/* decodage.c */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "decodage.h"

Noeud *chargerArbreDepuisCodes(const char *nomCodes)
{
    FILE *f = fopen(nomCodes, "r");
    Noeud *racine;
    int ascii;
    char code[300];

    if (f == NULL)
        return NULL;
    racine = allouerNoeud('\0', 0);
    if (racine == NULL) {
        fclose(f);
        return NULL;
    }

    while (fscanf(f, "%d %299s", &ascii, code) == 2) {
        Noeud *courant = racine;
        int i;
        for (i = 0; code[i] != '\0'; i++) {
            Noeud **suite = (code[i] == '0') ? &courant->gauche : &courant->droite;
            if (*suite == NULL) {
                *suite = allouerNoeud('\0', 0);
                if (*suite == NULL) {
                    libererArbre(racine);
                    fclose(f);
                    return NULL;
                }
            }
            courant = *suite;
        }
        courant->caractere = (unsigned char)ascii;   /* la feuille */
    }
    fclose(f);
    return racine;
}

int decoderFichier(const Noeud *racine, const char *nomCompresse, const char *nomSortie)
{
    FILE *in = fopen(nomCompresse, "rb");
    FILE *out;
    uint32_t nbBits;
    uint32_t i;
    const Noeud *courant = racine;
    int octet = 0;
    int c;

    if (in == NULL)
        return 0;
    nbBits = 0;
    for (i = 0; i < 4; i++) {
        c = fgetc(in);
        if (c == EOF) {
            fclose(in);
            return 0;
        }
        nbBits = (nbBits << 8) | (uint32_t)c;
    }

    out = fopen(nomSortie, "wb");
    if (out == NULL) {
        fclose(in);
        return 0;
    }

    for (i = 0; i < nbBits; i++) {
        int bit;
        if (i % 8 == 0) {
            octet = fgetc(in);
            if (octet == EOF) {          /* fichier tronqué */
                fclose(in);
                fclose(out);
                return 0;
            }
        }
        bit = (octet >> (7 - (i % 8))) & 1;
        courant = (bit == 0) ? courant->gauche : courant->droite;
        if (courant == NULL) {           /* fichier corrompu */
            fclose(in);
            fclose(out);
            return 0;
        }
        if (estFeuille(courant)) {
            fputc(courant->caractere, out);
            courant = racine;
        }
    }
    fclose(in);
    fclose(out);
    return 1;
}

int decompresserFichier(const char *nomCodes, const char *nomCompresse, const char *nomSortie)
{
    Noeud *racine = chargerArbreDepuisCodes(nomCodes);
    int ok;

    if (racine == NULL) {
        fprintf(stderr, "Erreur : impossible de lire '%s'\n", nomCodes);
        return 0;
    }
    ok = decoderFichier(racine, nomCompresse, nomSortie);
    if (ok)
        printf("Fichier decompresse : %s\n", nomSortie);
    else
        fprintf(stderr, "Erreur lors du decodage de '%s'\n", nomCompresse);
    libererArbre(racine);
    return ok;
}
