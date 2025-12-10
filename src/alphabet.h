#ifndef ALPHABET_H
#define ALPHABET_H

#include <stddef.h>

typedef struct
{
    int height;
    char **letters[26];
} Alphabet;

int load_alphabet(const char *filename, Alphabet *dest);
void free_alphabet(Alphabet *a);

#endif