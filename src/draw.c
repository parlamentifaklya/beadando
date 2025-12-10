#include "draw.h"
#include <stdio.h>
#include <ctype.h>
#include <string.h>

void draw_str(const Alphabet *a, const char *s)
{
    size_t len = strlen(s);

    for (int row = 0; row < a->height; row++)
    {
        for (size_t i = 0; i < len; i++)
        {
            char ch = tolower((unsigned char)s[i]);

            if ('a' <= ch && ch <= 'z')
            {
                int idx = ch - 'a';
                printf("%s", a->letters[idx][row]);
            } else
            {
                printf(" ");
            }
        }
        putchar('\n');
    }
    
}