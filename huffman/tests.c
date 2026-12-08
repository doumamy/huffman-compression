/* tests.c : tests unitaires simples (sans bibliothèque externe) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tests.h"
#include "huffman.h"
#include "codage.h"
#include "decodage.h"

static int nbTests = 0;
static int nbEchecs = 0;

#define VERIFIER(cond, message)                                         \
    do {                                                                \
        nbTests++;                                                      \
        if (cond) {                                                     \
            printf("  [OK]    %s\n", message);                          \
        } else {                                                        \
            printf("  [ECHEC] %s\n", message);                          \
            nbEchecs++;                                                 \
        }                                                               \
    } while (0)

/* Ecrit un texte dans un fichier (outil pour les tests). */
static void ecrireTexte(const char *nom, const char *contenu, size_t n)
{
    FILE *f = fopen(nom, "wb");
    fwrite(contenu, 1, n, f);
    fclose(f);
}

/* Compare deux fichiers : 1 s'ils sont identiques. */
static int memeContenu(const char *a, const char *b)
{
    size_t na = 0, nb = 0;
    unsigned char *ca = lireFichier(a, &na);
    unsigned char *cb = lireFichier(b, &nb);
    int ok = (ca != NULL && cb != NULL && na == nb && memcmp(ca, cb, na) == 0);
    free(ca);
    free(cb);
    return ok;
}

/* ---- Test 1 : operations du tas-min ---- */
static void testTas(void)
{
    int valeurs[] = {5, 3, 8, 1, 9, 2, 7};
    int i, n = 7, croissant = 1;
    unsigned long precedent = 0;
    TasMin *tas = creerTasMin(n);

    printf("Test du tas-min\n");
    VERIFIER(tas != NULL, "creerTasMin");
    for (i = 0; i < n; i++)
        insererTasMin(tas, allouerNoeud('a', valeurs[i]));
    VERIFIER(tas->taille == n, "insererTasMin : taille correcte");
    VERIFIER(insererTasMin(tas, allouerNoeud('z', 1)) == 0, "tas plein : insertion refusee");
    VERIFIER(tas->tab[0]->frequence == 1, "la racine contient le minimum");

    for (i = 0; i < n; i++) {
        Noeud *x = extraireTasMin(tas);
        if (x->frequence < precedent)
            croissant = 0;
        precedent = x->frequence;
        free(x);
    }
    VERIFIER(croissant, "extraireTasMin : extraction dans l'ordre croissant");
    VERIFIER(extraireTasMin(tas) == NULL, "extraction sur tas vide -> NULL");
    libererTas(tas);

    /* construireTasMin sur un tableau non trie */
    tas = creerTasMin(n);
    for (i = 0; i < n; i++)
        tas->tab[tas->taille++] = allouerNoeud('a', valeurs[i]);
    construireTasMin(tas);
    VERIFIER(tas->tab[0]->frequence == 1, "construireTasMin : minimum a la racine");
    for (i = 0; i < n; i++)
        free(tas->tab[i]);
    libererTas(tas);
}

/* ---- Test 2 : arbre et codes sur "abracadabra" ---- */
static void testArbre(void)
{
    const char *txt = "abracadabra";
    unsigned long freq[TAILLE_ALPHABET];
    char *codes[TAILLE_ALPHABET];
    TasMin *tas;
    Noeud *racine;
    int i, j, prefixe = 1;

    printf("Test de l'arbre de Huffman (abracadabra)\n");
    calculerFrequences((const unsigned char *)txt, strlen(txt), freq);
    VERIFIER(freq['a'] == 5 && freq['b'] == 2 && freq['r'] == 2 &&
             freq['c'] == 1 && freq['d'] == 1, "frequences correctes");
    VERIFIER(compterSymboles(freq) == 5, "5 symboles distincts");

    tas = initialiserTasMin(freq);
    racine = construireArbreHuffman(tas);
    libererTas(tas);
    VERIFIER(racine != NULL && racine->frequence == 11, "racine : frequence = 11");

    genererCodes(racine, codes);
    VERIFIER(strlen(codes['a']) == 1, "le caractere le plus frequent ('a') a le code le plus court");
    VERIFIER(coutTotalBits(codes, freq) == 23, "cout total optimal = 23 bits");

    for (i = 0; i < TAILLE_ALPHABET; i++)
        for (j = 0; j < TAILLE_ALPHABET; j++)
            if (i != j && codes[i] && codes[j] &&
                strncmp(codes[i], codes[j], strlen(codes[i])) == 0)
                prefixe = 0;
    VERIFIER(prefixe, "aucun code n'est prefixe d'un autre");

    libererCodes(codes);
    libererArbre(racine);
}

/* ---- Test 3 : compression puis decompression ---- */
static void testAllerRetour(const char *titre, const char *contenu, size_t n)
{
    char msg[200];
    printf("Test aller-retour : %s\n", titre);
    ecrireTexte("t_entree.txt", contenu, n);
    VERIFIER(compresserFichier("t_entree.txt", "t_codes.txt", "t_comp.bin", 0) == 1,
             "compression");
    VERIFIER(decompresserFichier("t_codes.txt", "t_comp.bin", "t_sortie.txt") == 1,
             "decompression");
    sprintf(msg, "le fichier decompresse est identique a l'original (%s)", titre);
    VERIFIER(memeContenu("t_entree.txt", "t_sortie.txt"), msg);
}

int lancerTests(void)
{
    const char *phrase = "huffman compresse les textes sans aucune perte d'information !\n";
    char binaire[256];
    int i;

    testTas();
    testArbre();
    testAllerRetour("phrase", phrase, strlen(phrase));
    testAllerRetour("un seul caractere repete", "aaaaaaaaaa", 10);
    testAllerRetour("un seul caractere", "x", 1);
    for (i = 0; i < 256; i++)       /* tous les octets, frequences variees */
        binaire[i] = (char)i;
    testAllerRetour("256 octets differents", binaire, 256);

    printf("Test fichier vide\n");
    ecrireTexte("t_vide.txt", "", 0);
    {
        int r;

        r = compresserFichier("t_vide.txt", "t_codes.txt", "t_comp.bin", 0);
        VERIFIER(r == 0, "un fichier vide est refuse proprement");
    }

    remove("t_entree.txt"); remove("t_sortie.txt"); remove("t_codes.txt");
    remove("t_comp.bin");   remove("t_vide.txt");

    printf("\n=== %d tests, %d echec(s) ===\n", nbTests, nbEchecs);
    return nbEchecs == 0 ? 0 : 1;
}
