
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 4096

int main(int argc, char *argv[]) {

    if (argc != 3) {
        printf("Usage: %s source destination\n", argv[0]);
        return 1;
    }

    FILE *source = fopen(argv[1], "rb");

    if (source == NULL) {
        perror("fopen source");
        return 1;
    }

    FILE *destination = fopen(argv[2], "wb");

    if (destination == NULL) {
        perror("fopen destination");
        fclose(source);
        return 1;
    }

    char buffer[BUFFER_SIZE];
    size_t n;

    while ((n = fread(buffer, 1, sizeof(buffer), source)) > 0) {

        size_t written = fwrite(buffer, 1, n, destination);

        if (written != n) {
            perror("fwrite");
            fclose(source);
            fclose(destination);
            return 1;
        }
    }

    if (ferror(source)) {
        perror("fread");
    }

    fclose(source);
    fclose(destination);

    return 0;
}
