#include "alphabet.h"
#include "draw.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

static void remove_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Hasznalat: %s <abece_fajl>\n", argv[0]);
        fprintf(stderr, "Pelda: %s alphabet.txt\n", argv[0]);
        return 1;
    }

    Alphabet *alphabet = load_alphabet(argv[1]);
    if (!alphabet) {
        return 1;
    }

    printf("ASCII Art Generator\n");
    printf("Irj be szoveget (EOF: Linux Ctrl+D, Windows Ctrl+Z+Enter):\n\n");

    char input[MAX_LINE_LENGTH];
    
    while (fgets(input, sizeof(input), stdin)) {
        remove_newline(input);
        
        if (strlen(input) > 0) {
            draw_str(input, alphabet);
            printf("\n");
        }
    }

    printf("\nViszlat!\n");
    
    free_alphabet(alphabet);
    
    return 0;
}