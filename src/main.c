#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "args.h"
#define SIZE 30000

int main(int argc, char** argv) {
    int8_t* buffer = malloc(sizeof(int8_t)*SIZE);
    int8_t* ptr = buffer;
    FILE* f; 
    Args a;

    int result = parser(argc, argv, &a);

    if (result) { return -1;}
    
    f = fopen(a.filename,"r");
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

        switch(code[i]) {
            case '>':
                ptr++;break;
            case '<':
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

