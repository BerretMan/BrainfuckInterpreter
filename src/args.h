#ifndef _ARGS_H
#define _ARGS_H 

typedef struct {
    char* filename;
} Args;

int parser(int argc, char** argv,Args* a);
#endif
