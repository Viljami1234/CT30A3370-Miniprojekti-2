#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {

        // Tarkistus onko ohjelmalla tiedosto
        if (argc < 2) {
                printf("my-unzip: file1 [file2 ...]\n");
                exit(1);
        }

        // Otetaan pakattu tiedosto käsittelyyn
        for (int i = 1; i < argc; i++) {
                FILE *file = fopen(argv[i], "rb");

                if (file == NULL) {
                        exit(1);
                }

                int count;
                char character;

                // Luetaan paketti ja sen merkit
                while (fread(&count, sizeof(int), 1, file) == 1) {
                        if (fread(&character, sizeof(char), 1, file) != 1) {
                                fclose(file);
                                exit(1);
                        }

                        // Kirjoitetaan tiedosto "alkuperäiseen" muotoon
                        for (int j = 0; j < count; j++) {
                                printf("%c", character);
                        }
                }

                fclose(file);
        }

        return 0;
}
