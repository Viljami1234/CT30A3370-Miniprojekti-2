#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {

        // Tarkistetaan, onko ohjelmalle annettu hakusana
        if (argc < 2) {
                printf("my-grep: searchterm [file ...]\n");
                exit(1);
        }

        // Luetaan standardisyötteestä ja etsitään hakusanaa
        if (argc == 2) {
                char *line = NULL;
                size_t capacity = 0;

                while (getline(&line, &capacity, stdin) != -1) {
                        if (strstr(line, argv[1]) != NULL) {
                                printf("%s", line);
                        }
                }

                free(line);
        }

        // Tiedostojen avaus, lukeminen ja hakusanan tarkistus
        if (argc >= 3) {
                for (int i = 2; i < argc; i++) {
                        FILE *file = fopen(argv[i], "r");

                        if (file == NULL) {
                                printf("my-grep: cannot open file\n");
                                exit(1);
                        }

                        char *line = NULL;
                        size_t capacity = 0;

                        while (getline(&line, &capacity, file) != -1) {
                                if (strstr(line, argv[1]) != NULL) {
                                        printf("%s", line);
                                }
                        }

                        free(line);
                        fclose(file);
                }
        }

        return 0;
}

