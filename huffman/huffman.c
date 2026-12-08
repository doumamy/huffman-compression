/* huffman.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "huffman.h"

TasMin *initialiserTasMin(const unsigned long freq[TAILLE_ALPHABET])
{
    int i, nb = compterSymboles(freq);
    TasMin *tas;

    if (nb == 0)
        return NULL;
    tas = creerTasMin(nb);
    if (tas == NULL)
        return NULL;
    for (i = 0; i < TAILLE_ALPHABET; i++) {
        if (freq[i] > 0) {
            Noeud *n = allouerNoeud((unsigned char)i, freq[i]);
            if (n == NULL) {
                /* nettoyage en cas d'erreur mémoire */
                int k;
                for (k = 0; k < tas->taille; k++)
                    free(tas->tab[k]);
                libererTas(tas);
                return NULL;
            }
            tas->tab[tas->taille++] = n;
        }
    }
    construireTasMin(tas);
    return tas;
}

Noeud *construireArbreHuffman(TasMin *tas)
{
    Noeud *g, *d, *pere;

    if (tas == NULL || tas->taille == 0)
        return NULL;

    while (!tailleUn(tas)) {
        g = extraireTasMin(tas);
        d = extraireTasMin(tas);
        pere = allouerNoeud('\0', g->frequence + d->frequence);
        if (pere == NULL)
            return NULL;
        pere->gauche = g;   /* 0 */
        pere->droite = d;   /* 1 */
        insererTasMin(tas, pere);
    }
    return extraireTasMin(tas);   /* la racine */
}

static char *dupliquer(const char *s)
{
    char *copie = (char *)malloc(strlen(s) + 1);
    if (copie != NULL)
        strcpy(copie, s);
    return copie;
}

/* Parcours récursif : on ajoute '0' en descendant à gauche, '1' à droite. */
static void parcourir(const Noeud *n, char *buffer, int profondeur,
                      char *codes[TAILLE_ALPHABET])
{
    if (n == NULL)
        return;
    if (estFeuille(n)) {
        if (profondeur == 0) {          /* arbre réduit à une seule feuille */
            buffer[0] = '0';
            buffer[1] = '\0';
        } else {
            buffer[profondeur] = '\0';
        }
        codes[n->caractere] = dupliquer(buffer);
        return;
    }
    buffer[profondeur] = '0';
    parcourir(n->gauche, buffer, profondeur + 1, codes);
    buffer[profondeur] = '1';
    parcourir(n->droite, buffer, profondeur + 1, codes);
}

void genererCodes(const Noeud *racine, char *codes[TAILLE_ALPHABET])
{
    char buffer[TAILLE_ALPHABET + 2];
    int i;
    for (i = 0; i < TAILLE_ALPHABET; i++)
        codes[i] = NULL;
    parcourir(racine, buffer, 0, codes);
}

void imprimerCodes(char *codes[TAILLE_ALPHABET], const unsigned long freq[TAILLE_ALPHABET])
{
    int i;
    printf("--- Codes de Huffman ---\n");
    for (i = 0; i < TAILLE_ALPHABET; i++) {
        if (codes[i] == NULL)
            continue;
        if (isprint(i))
            printf("'%c' (freq %lu) -> %s\n", i, freq[i], codes[i]);
        else
            printf("ASCII %3d (freq %lu) -> %s\n", i, freq[i], codes[i]);
    }
}

void libererCodes(char *codes[TAILLE_ALPHABET])
{
    int i;
    for (i = 0; i < TAILLE_ALPHABET; i++) {
        free(codes[i]);
        codes[i] = NULL;
    }
}

unsigned long coutTotalBits(char *codes[TAILLE_ALPHABET], const unsigned long freq[TAILLE_ALPHABET])
{
    int i;
    unsigned long total = 0;
    for (i = 0; i < TAILLE_ALPHABET; i++)
        if (codes[i] != NULL)
            total += freq[i] * strlen(codes[i]);
    return total;
}
