
#include <stdio.h>
#include <ctype.h>

int main(int argc, char *argv[]) {

    if (argc != 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");

    if (fp == NULL) {
        perror("fopen");
        return 1;
    }

    int ch;
    int inside_word = 0;

    long lines = 0;
    long words = 0;
    long bytes = 0;

    while ((ch = fgetc(fp)) != EOF) {

        bytes++;

        if (ch == '\n') {
            lines++;
        }

        if (isspace((unsigned char)ch)) {

            inside_word = 0;

        } else {

            if (!inside_word) {
                words++;
            }

            inside_word = 1;
        }
    }

    if (ferror(fp)) {
        perror("fgetc");
        fclose(fp);
        return 1;
    }

    printf("Lines: %ld\n", lines);
    printf("Words: %ld\n", words);
    printf("Bytes: %ld\n", bytes);

    fclose(fp);

    return 0;
}
