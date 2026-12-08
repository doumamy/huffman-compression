/* tasmin.h : collection = tas-min (tableau de pointeurs vers des noeuds) */
#ifndef TASMIN_H
#define TASMIN_H

#include "noeud.h"

typedef struct {
    Noeud **tab;     /* tableau de pointeurs sur Noeud */
    int taille;      /* nombre d'éléments actuellement dans le tas */
    int capacite;    /* nombre maximum d'éléments */
} TasMin;

/* Crée un tas-min vide de capacité donnée (NULL en cas d'erreur). */
TasMin *creerTasMin(int capacite);

/* Échange deux pointeurs de noeuds. */
void echanger(Noeud **a, Noeud **b);

/* Rétablit la propriété de tas-min à partir de l'indice i
   (les sous-arbres de i sont supposés déjà être des tas-min). */
void entasserMin(TasMin *tas, int i);

/* Extrait et retourne le noeud de fréquence minimale (NULL si tas vide). */
Noeud *extraireTasMin(TasMin *tas);

/* Insère un noeud dans le tas. Retourne 1 si OK, 0 si le tas est plein. */
int insererTasMin(TasMin *tas, Noeud *n);

/* Transforme le tableau (déjà rempli) en tas-min. */
void construireTasMin(TasMin *tas);

/* Retourne 1 si le tas ne contient qu'un seul noeud. */
int tailleUn(const TasMin *tas);

/* Affiche le contenu du tas (pour les tests). */
void afficherTas(const TasMin *tas);

/* Libère le tableau et la structure (PAS les noeuds). */
void libererTas(TasMin *tas);

#endif
