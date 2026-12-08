/* tasmin.c */
#include <stdio.h>
#include <stdlib.h>
#include "tasmin.h"

TasMin *creerTasMin(int capacite)
{
    TasMin *tas;
    if (capacite <= 0)
        return NULL;
    tas = (TasMin *)malloc(sizeof(TasMin));
    if (tas == NULL)
        return NULL;
    tas->tab = (Noeud **)malloc(capacite * sizeof(Noeud *));
    if (tas->tab == NULL) {
        free(tas);
        return NULL;
    }
    tas->taille = 0;
    tas->capacite = capacite;
    return tas;
}

void echanger(Noeud **a, Noeud **b)
{
    Noeud *tmp = *a;
    *a = *b;
    *b = tmp;
}

void entasserMin(TasMin *tas, int i)
{
    int plusPetit = i;
    int g = 2 * i + 1;   /* fils gauche */
    int d = 2 * i + 2;   /* fils droit  */

    if (g < tas->taille && tas->tab[g]->frequence < tas->tab[plusPetit]->frequence)
        plusPetit = g;
    if (d < tas->taille && tas->tab[d]->frequence < tas->tab[plusPetit]->frequence)
        plusPetit = d;

    if (plusPetit != i) {
        echanger(&tas->tab[i], &tas->tab[plusPetit]);
        entasserMin(tas, plusPetit);
    }
}

Noeud *extraireTasMin(TasMin *tas)
{
    Noeud *min;
    if (tas == NULL || tas->taille == 0)
        return NULL;
    min = tas->tab[0];
    tas->tab[0] = tas->tab[tas->taille - 1];  /* le dernier devient la racine */
    tas->taille--;
    entasserMin(tas, 0);
    return min;
}

int insererTasMin(TasMin *tas, Noeud *n)
{
    int i;
    if (tas == NULL || tas->taille >= tas->capacite)
        return 0;
    i = tas->taille;
    tas->taille++;
    tas->tab[i] = n;
    /* on remonte le noeud tant qu'il est plus petit que son père */
    while (i > 0 && tas->tab[(i - 1) / 2]->frequence > tas->tab[i]->frequence) {
        echanger(&tas->tab[i], &tas->tab[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
    return 1;
}

void construireTasMin(TasMin *tas)
{
    int i;
    for (i = tas->taille / 2 - 1; i >= 0; i--)
        entasserMin(tas, i);
}

int tailleUn(const TasMin *tas)
{
    return tas != NULL && tas->taille == 1;
}

void afficherTas(const TasMin *tas)
{
    int i;
    printf("Tas (taille=%d) : ", tas->taille);
    for (i = 0; i < tas->taille; i++) {
        if (estFeuille(tas->tab[i]))
            printf("['%c':%lu] ", tas->tab[i]->caractere, tas->tab[i]->frequence);
        else
            printf("[*:%lu] ", tas->tab[i]->frequence);
    }
    printf("\n");
}

void libererTas(TasMin *tas)
{
    if (tas == NULL)
        return;
    free(tas->tab);
    free(tas);
}
