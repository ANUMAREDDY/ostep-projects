#include <stdio.h>
#include <stdlib.h>

int zip_files(int argc, char *argv[]);

int main(int argc, char *argv[])
{
    if (argc < 2) {
        printf("wzip: file1 [file2 ...]\n");
        exit(1);
    }
    return zip_files(argc, argv);
}

int zip_files(int argc, char *argv[])
{
    int count = 0;
    int prev_char = EOF;

    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "rb");
        if (fp == NULL) {
            perror("wzip");
            return 1;
        }

        int c;
        while ((c = fgetc(fp)) != EOF) {
            if (prev_char == EOF) {
                prev_char = c;
                count = 1;
            }
            else if (c == prev_char) {
                count++;
            } else {
                unsigned char byte = (unsigned char)prev_char;
                if (fwrite(&count, sizeof(count), 1, stdout) != 1 ||
                    fwrite(&byte, sizeof(byte), 1, stdout) != 1) {
                    fclose(fp);
                    return 1;
                }
                prev_char = c;
                count = 1;
            }
        }

        if (ferror(fp)) {
            perror("wzip");
            fclose(fp);
            return 1;
        }
        fclose(fp);
    }

    if (prev_char != EOF) {
        unsigned char byte = (unsigned char)prev_char;
        if (fwrite(&count, sizeof(count), 1, stdout) != 1 ||
            fwrite(&byte, sizeof(byte), 1, stdout) != 1) {
            return 1;
        }
    }

    return 0;
}