#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "args.h"
#define SIZE 30000

int main(int argc, char** argv) {
    int8_t* buffer = malloc(sizeof(int8_t)*SIZE);
    int8_t* ptr = buffer;
    int n_line=1;
    int n_col=0;

    char b[1024];
    FILE* f; 
    Args a;

    int result = parser(argc, argv, &a);

    if (result) { return -1;}
    
    f = fopen(a.filename,"r");

    if (f==NULL) {
        printf("%s not exist", a.filename);
        return -1;
    }
    // size of f 
    fseek(f,0,SEEK_END);     
    char* code = malloc(ftell(f)+1);
    fseek(f,0,SEEK_SET);

    int i=0;
    char c;
    while ((c = fgetc(f)) != EOF) {
       code[i] = c;i++;
    }
     
    i=0;
    while(code[i] != '\0') {
        n_col++;
        switch(code[i]) {
            case '\n':
                n_line++;n_col=0;break;
            case '#': 
                while (code[i]!='\n') {i++;};
                n_col=0;n_line++;break;
            case '>':
                ptr++;break;
            case '<':
                // IllegalMemorryAccess
                if (ptr==buffer) {
                    fseek(f,0,SEEK_SET);
                    int j=1;
                    printf("IllegalMemorryAccess: line %d\n\n",n_line);
                    while (fgets(b,sizeof(b),f) != NULL) {
                        if (j==n_line) {
                            for (int k=0;k<strlen(b);k++) {
                                if (k == n_col-1) {
                                    printf("%s%c%s","\e[0;31m",b[k],"\e[0;37m");
                                }
                                printf("%c",b[k]);
                            }
                        }
                        j++;
                    }
                    return -1;
                }
                ptr--;break;
            case '+':
                (*ptr)++;break;
            case '-':
                (*ptr)--;break;
            case '.':
                printf("%c",*ptr);break;
            case ',':
                scanf(" %c",ptr);break;
            
            case '[':
                if (*ptr ==0) {
                    int deep = 1;
                    while (deep !=0) {
                        i++;
                        if (code[i] == '[') deep++;
                        if (code[i] == ']') deep--;
                    }
                }
                break; 

            case ']':
                if (*ptr==0) break;
                
                int deep = 1;
                while (deep !=0) {
                    i--;
                    if (code[i] == ']') deep++;
                    if (code[i] == '[') deep--;
                }
        }
        i++;
    }

    free(buffer);
    return 0;
}

