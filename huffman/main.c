/* main.c : programme principal (menu en ligne de commande)
 *
 * Utilisation :
 *   ./huffman compresser   entree.txt            -> codes.txt + texte_code.bin
 *   ./huffman decompresser texte_decode.txt      -> relit codes.txt + texte_code.bin
 *   ./huffman tests                              -> lance les tests
 */
#include <stdio.h>
#include <string.h>
#include "codage.h"
#include "decodage.h"
#include "tests.h"

#define FICHIER_CODES    "codes.txt"
#define FICHIER_COMPRESSE "texte_code.bin"

static void afficherAide(const char *prog)
{
    printf("Utilisation :\n");
    printf("  %s compresser   <fichier_source>\n", prog);
    printf("  %s decompresser <fichier_sortie>\n", prog);
    printf("  %s tests\n", prog);
}

int main(int argc, char *argv[])
{
    if (argc == 2 && strcmp(argv[1], "tests") == 0)
        return lancerTests();

    if (argc == 3 && strcmp(argv[1], "compresser") == 0)
        return compresserFichier(argv[2], FICHIER_CODES, FICHIER_COMPRESSE, 1) ? 0 : 1;

    if (argc == 3 && strcmp(argv[1], "decompresser") == 0)
        return decompresserFichier(FICHIER_CODES, FICHIER_COMPRESSE, argv[2]) ? 0 : 1;

    afficherAide(argv[0]);
    return 1;
}
