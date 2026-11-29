#include <stdlib.h>
#include <stdio.h>
#include <string.h>


static void printMatchingLines(FILE *fp, const char *searchTerm) {
    char *line = NULL;
    size_t len = 0;

    while (getline(&line, &len, fp) != -1) {
        if (strstr(line, searchTerm))
            printf("%s", line);
    }

    free(line);
}

int findMatchingTerms(int argc, char *searchTerm, char *argv[]) {
    if (argc == 2) {
        printMatchingLines(stdin, searchTerm);
        return 0;
    }

    for (int i = 2; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL) {
            printf("wgrep: cannot open file\n");
            exit(1);
        }

        printMatchingLines(fp, searchTerm);
        fclose(fp);
    }

    return 0;
}


int main(int argc, char* argv[]){
int status=0;
if(argc < 2){
    printf("wgrep: searchterm [file ...]\n");
    exit(1);
}
else{
    status = findMatchingTerms(argc, argv[1], argv);
}
return status;
}