#include "draw.h"
#include "alphabet.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void draw_str(const char *str, const Alphabet *alphabet) {
    if (!str || !alphabet) {
        return;
    }

    for (int line = 0; line < alphabet->height; line++) {
        for (size_t i = 0; i < strlen(str); i++) {
            char c = tolower((unsigned char)str[i]);
            
            if (c >= 'a' && c <= 'z') {
                int letter_idx = c - 'a';
                int idx = letter_idx * alphabet->height + line;
                printf("%s", alphabet->lines[idx]);
            } else if (c == ' ') {
                printf("   ");
            }
        }
        printf("\n");
    }
}