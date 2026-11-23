#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {

        // Tarkastus onko ohjelmalle annettu tiedosto
        if (argc < 2) {
                printf("my-zip: file1 [file2 ...]\n");
                exit(1);
        }

        int previous_character = EOF;
        int count = 0;

        // Tiedoston / tiedostojen avaaminen (rb) avaa tiedoston binääriseen lukutilaan
        for (int i = 1; i < argc; i++) {
                FILE *file = fopen(argv[i], "rb");

                if (file == NULL) {
                        exit(1);
                }

                int character;

                // RLE-pakkaus // Tarkastus onko ohjelmalle annettu tiedosto
                while ((character = fgetc(file)) != EOF) {
                        if (character == previous_character) {
                                count++;
                        } else {
                                if (count > 0) {
                                        fwrite(&count, sizeof(int), 1, stdout);
                                        fputc(previous_character, stdout);
                                }

                                previous_character = character;
                                count = 1;
                        }
                }

                fclose(file);
        }

        // Viimeisten merkkien kirjoitus
        if (count > 0) {
                fwrite(&count, sizeof(int), 1, stdout);
                fputc(previous_character, stdout);
        }

        return 0;
}
