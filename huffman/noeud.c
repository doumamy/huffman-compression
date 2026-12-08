/* noeud.c */
#include <stdlib.h>
#include "noeud.h"

Noeud *allouerNoeud(unsigned char caractere, unsigned long frequence)
{
    Noeud *n = (Noeud *)malloc(sizeof(Noeud));
    if (n == NULL)
        return NULL;
    n->caractere = caractere;
    n->frequence = frequence;
    n->gauche = NULL;
    n->droite = NULL;
    return n;
}

int estFeuille(const Noeud *n)
{
    return n != NULL && n->gauche == NULL && n->droite == NULL;
}

void libererArbre(Noeud *racine)
{
    if (racine == NULL)
        return;
    libererArbre(racine->gauche);
    libererArbre(racine->droite);
    free(racine);
}
