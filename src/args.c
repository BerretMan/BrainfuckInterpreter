#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "args.h"

int parser(int argc, char** argv,Args* a) {
    if (argc <2) {
        printf("Error, filename missing. The correct way is\n ./main <nameOfFile> or\n ./main -f <nameOfFile>");
        return 1;
    }

    int opt;
    char* filename= NULL;


    while((opt = getopt(argc,argv,"f:h")) !=-1) {
        switch(opt) {
        case 'f':
            filename=optarg;
            break;
        case 'h':
            system("man ../bf.1");
            return 1;
            
        }
    }


    if (filename == NULL && optind < argc) {
        filename = argv[optind];
    }

    a->filename=filename;
    return 0;
}
