/* fichier.c */
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "fichier.h"

unsigned char *lireFichier(const char *nomFichier, size_t *taille)
{
    FILE *f = fopen(nomFichier, "rb");
    long n;
    unsigned char *buffer;

    if (f == NULL)
        return NULL;
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    rewind(f);
    if (n < 0) {
        fclose(f);
        return NULL;
    }
    buffer = (unsigned char *)malloc(n > 0 ? (size_t)n : 1);
    if (buffer == NULL) {
        fclose(f);
        return NULL;
    }
    *taille = fread(buffer, 1, (size_t)n, f);
    fclose(f);
    return buffer;
}

void calculerFrequences(const unsigned char *texte, size_t taille,
                        unsigned long freq[TAILLE_ALPHABET])
{
    size_t i;
    for (i = 0; i < TAILLE_ALPHABET; i++)
        freq[i] = 0;
    for (i = 0; i < taille; i++)
        freq[texte[i]]++;
}

int compterSymboles(const unsigned long freq[TAILLE_ALPHABET])
{
    int i, nb = 0;
    for (i = 0; i < TAILLE_ALPHABET; i++)
        if (freq[i] > 0)
            nb++;
    return nb;
}

void afficherFrequences(const unsigned long freq[TAILLE_ALPHABET])
{
    int i;
    printf("--- Alphabet et frequences ---\n");
    for (i = 0; i < TAILLE_ALPHABET; i++) {
        if (freq[i] == 0)
            continue;
        if (isprint(i))
            printf("'%c' (ASCII %3d) : %lu\n", i, i, freq[i]);
        else
            printf("    (ASCII %3d) : %lu\n", i, freq[i]);
    }
}
