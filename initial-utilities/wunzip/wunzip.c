#include <stdio.h>
#include <stdlib.h>


int unzip_files(int argc, char *argv[]){

    for(int i = 1; i < argc; i++){
        FILE *fp = fopen(argv[i], "rb");
        if (fp == NULL) {
            perror("wunzip");
            return 1;
        }
        int count;
        unsigned char byte;
        while(fread(&count, sizeof(int), 1, fp) == 1 &&
        fread(&byte, sizeof(byte), 1, fp) == 1) {
            for(int j=0; j<count; j++){
                printf("%c", byte);
            }
        }
        if (ferror(fp)) {
            perror("wunzip");
            fclose(fp);
            return 1;
        }
        fclose(fp);
    }
    return 0;
}

int main(int argc, char* argv[]){
    if (argc < 2) {
        printf("wunzip: file1 [file2 ...]\n");
        exit(1);
    }
    return unzip_files(argc, argv);
}