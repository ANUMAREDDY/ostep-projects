#include <stdio.h>
#include <stdlib.h>

int readAndPrintFiles(int argc, char *argv[]){

    for(int i =1; i < argc; i++){
        FILE *fp = fopen(argv[i], "r");
        if(fp==NULL){
            printf("wcat: cannot open file\n");
            exit(1);
        }
        char buffer[1024];
        while(fgets(buffer, sizeof(buffer),fp) != NULL)
            printf("%s", buffer);
        fclose(fp);
    }
    exit(0);
}



int main(int argc, char *argv[]){ 
    
    //argc says total count of arguments passed from command line.
    //Ex: ./wcat a b c 
    //argc will be 4 in this case (./wcat, a, b, c)
    //argv stands for argument vector which is an array of strings containing the actual 
    //-arguments passed from the command line.
    //Ex: argv[0] will be "./wcat", argv[1] will be "a", argv[2] will be "b", argv[3] will 
    //-be "c" in the above example.
    int status = 0;
    if(argc > 1){
        status = readAndPrintFiles(argc, argv);
    }
    return status;
}

//g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o main && ./main
//g++ = g++ is the GNU C++ compiler.
// -std = Structured bindings were added in C++17, without -std=c++17 the compiler might reject this.
// -Wall = Enables most common compiler warnings.
// -Wextra = Enables additional compiler warnings.
// -pedantic = Warns about non-standard C++ code.
//GCC sometimes allows convenient extensions that are not officially part of C++.
// -o = Specifies the name of the output executable.