#ifndef ALPHABET_H
#define ALPHABET_H

#define ALPHABET_SIZE 26

typedef struct {
    char **lines;
    int height;
} Alphabet;

Alphabet* load_alphabet(const char *filename);

void free_alphabet(Alphabet *alphabet);

#endif