/* noeud.h : structure de noeud de l'arbre de Huffman */
#ifndef NOEUD_H
#define NOEUD_H

/* Feuille  : contient un caractère et sa fréquence.
   Noeud interne : pas d'information utile (caractere = '\0'),
   frequence = somme des fréquences des deux fils.
   Convention : fils gauche = bit 0, fils droit = bit 1. */
typedef struct Noeud {
    unsigned char caractere;
    unsigned long frequence;
    struct Noeud *gauche;
    struct Noeud *droite;
} Noeud;

/* Alloue un nouveau noeud (sans fils). Retourne NULL si malloc échoue. */
Noeud *allouerNoeud(unsigned char caractere, unsigned long frequence);

/* Retourne 1 si le noeud est une feuille, 0 sinon. */
int estFeuille(const Noeud *n);

/* Libère récursivement tout l'arbre. */
void libererArbre(Noeud *racine);

#endif
