#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {

        // Tiedoston avaus + luettavaksi
        for (int i = 1; i < argc; i++) {
                FILE *file = fopen(argv[i], "r");

                if (file == NULL) {
                        printf("my-cat: cannot open file\n");
                        exit(1);
                }

                char buffer[512];

                // Tiedoston luku ja tulostus
                while (fgets(buffer, sizeof(buffer), file) != NULL) {
                        printf("%s", buffer);
                }

                fclose(file);
        }

        return 0;
}
