#include<stdio.h>
#include"type.h"
#include "lexical.h"

int main(int argc,char *argv[]){
    
    LexInfo lexinfo;

    if(argc!=2){
        printf("Invalid Input\n");
        return e_failure;
    }

    if(read_and_validate_args(argv,&lexinfo)==e_failure){
        return e_failure;
    }
    else{
        if(do_lexical_analysis(&lexinfo)==e_success){
            printf("Analysis is Success\n");
        }
    }

    return 0;
}