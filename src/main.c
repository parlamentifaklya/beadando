#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "alphabet.h"
#include "draw.h"

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        fprintf(stderr, "Használat: %s <alphabet_file>\n", argv[0]);
        return 1;
    }

    Alphabet a;
    if (!load_alphabet(argv[1], &a))
    {
        fprintf(stderr, "Az ABC betöltése sikertelen!\n");
        return 1;
    }
    
    char buffer[2048];

    printf("Adj meg szöveget (EOF a kilépéshez):\n");

    while (fgets(buffer, sizeof(buffer), stdin))
    {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n')
        {
            buffer[len - 1] = '\0';
        }

        if (buffer[0] == '\0')
        {
            printf("(üres sor)\n");
            continue;
        }
        
        draw_str(&a, buffer);
    }

    free_alphabet(&a);
    return 0;
}