#include "alphabet.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void remove_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

Alphabet* load_alphabet(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        fprintf(stderr, "Hiba: Nem sikerult megnyitni a fajlt: %s\n", filename);
        return NULL;
    }

    Alphabet *alphabet = (Alphabet*)malloc(sizeof(Alphabet));
    if (!alphabet) {
        fprintf(stderr, "Hiba: Memoriafoglalas sikertelen!\n");
        fclose(f);
        return NULL;
    }

    if (fscanf(f, "%d\n", &alphabet->height) != 1) {
        fprintf(stderr, "Hiba: Nem sikerult beolvasni a magassagot!\n");
        free(alphabet);
        fclose(f);
        return NULL;
    }

    alphabet->lines = (char**)malloc(ALPHABET_SIZE * alphabet->height * sizeof(char*));
    if (!alphabet->lines) {
        fprintf(stderr, "Hiba: Memoriafoglalas sikertelen!\n");
        free(alphabet);
        fclose(f);
        return NULL;
    }

    for (int letter = 0; letter < ALPHABET_SIZE; letter++) {
        for (int line = 0; line < alphabet->height; line++) {
            char buffer[256];
            if (!fgets(buffer, sizeof(buffer), f)) {
                fprintf(stderr, "Hiba: Varatlan fajl vege!\n");
                for (int i = 0; i < letter * alphabet->height + line; i++) {
                    free(alphabet->lines[i]);
                }
                free(alphabet->lines);
                free(alphabet);
                fclose(f);
                return NULL;
            }
            
            remove_newline(buffer);
            
            int idx = letter * alphabet->height + line;
            alphabet->lines[idx] = (char*)malloc((strlen(buffer) + 1) * sizeof(char));
            if (!alphabet->lines[idx]) {
                fprintf(stderr, "Hiba: Memoriafoglalas sikertelen!\n");
                for (int i = 0; i < idx; i++) {
                    free(alphabet->lines[i]);
                }
                free(alphabet->lines);
                free(alphabet);
                fclose(f);
                return NULL;
            }
            strcpy(alphabet->lines[idx], buffer);
        }
    }

    fclose(f);
    return alphabet;
}

void free_alphabet(Alphabet *alphabet) {
    if (!alphabet) {
        return;
    }
    
    if (alphabet->lines) {
        for (int i = 0; i < ALPHABET_SIZE * alphabet->height; i++) {
            free(alphabet->lines[i]);
        }
        free(alphabet->lines);
    }
    
    free(alphabet);
}