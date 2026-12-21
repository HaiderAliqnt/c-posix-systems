
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 20

int main() {

    int original[N];
    int loaded[N];

    srand((unsigned int)time(NULL));

    // Generate random integers
    for (int i = 0; i < N; i++) {
        original[i] = rand() % 100;
    }

    // Write binary file
    FILE *fp = fopen("numbers.bin", "wb");

    if (fp == NULL) {
        perror("fopen");
        return 1;
    }

    size_t written = fwrite(
        original,
        sizeof(int),
        N,
        fp
    );

    if (written != N) {
        printf("Write error\n");
        fclose(fp);
        return 1;
    }

    fclose(fp);

    // Read binary file
    fp = fopen("numbers.bin", "rb");

    if (fp == NULL) {
        perror("fopen");
        return 1;
    }

    size_t read_count = fread(
        loaded,
        sizeof(int),
        N,
        fp
    );

    if (read_count != N) {
        printf("Read error\n");
        fclose(fp);
        return 1;
    }

    fclose(fp);

    // Verify
    int correct = 1;

    for (int i = 0; i < N; i++) {

        if (original[i] != loaded[i]) {
            correct = 0;
            break;
        }
    }

    printf("Original values:\n");

    for (int i = 0; i < N; i++) {
        printf("%d ", original[i]);
    }

    printf("\nLoaded values:\n");

    for (int i = 0; i < N; i++) {
        printf("%d ", loaded[i]);
    }

    printf("\nVerification: %s\n",
           correct ? "SUCCESS" : "FAILED");

    return 0;
}
