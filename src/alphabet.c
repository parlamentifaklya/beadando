#include "alphabet.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int load_alphabet(const char *filename, Alphabet *dest)
{
    FILE *f = fopen(filename, "r");
    if (!f)
    {
        perror("Hiba a fájl megynitásakor!");
        return 0;
    }
    
    if (fscanf(f, "%d\n", &dest->height) != 1 || dest->height <= 0)
    {
        fprintf(stderr, "Hibás magasság érték!\n");
        fclose(f);
        return 0;
    }

    for (int i = 0; i < 26; i++)
    {
        dest->letters[i] = NULL;
    }

    char buffer[2048];
    
    for (int c = 0; c < 26; c++)
    {
        dest->letters[c] = malloc(sizeof(char*) * dest->height);
        if (!dest->letters[c])
        {
            fclose(f);
            return 0;
        }

        for (int row = 0; row < dest->height; row++)
        {
            if (!fgets(buffer, sizeof(buffer), f))
            {
                fprintf(stderr, "ABC fájl túl rövid!\n");
                fclose(f);
                return 0;
            }
            
            size_t len = strlen(buffer);
            if (len > 0)
            {
                buffer[len - 1] = '\0';
            }

            dest->letters[c][row] = malloc(strlen(buffer) + 1);
            if (!dest->letters[c][row])
            {
                fclose(f);
                return 0;
            }
            strcpy(dest->letters[c][row], buffer);
        }
    }
    
    fclose(f);
    return 1;
}

void free_alphabet(Alphabet *a)
{
    for (int c = 0; c < 26; c++)
    {
        if (a->letters[c])
        {
            for (int row = 0; row < a->height; row++)
            {
                free(a->letters[c][row]);
            }
            free(a->letters[c]);
        }   
    }
}