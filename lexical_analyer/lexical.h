#ifndef LEXICAL_H
#define LEXICAL_H

#include "type.h"

typedef struct {
    //FILE INFO //
    char *file_name; 
    FILE *fptr;

    //CHARCTER AND TOKEN INFO //
    char ch;
    char token[100];
}LexInfo;

//VALIDATE ARGUMNETS//
Status read_and_validate_args(char *argv[],LexInfo *lexinfo);

//Perform the lexiacl Analysis//
Status do_lexical_analysis(LexInfo *lexinfo);

//Get next character from the file//
Status get_next_character(LexInfo *lexinfo);

//Identify the token//
Status identify_token(LexInfo *lexinfo);

//Identify preprocessor directives//
Status identify_preprocessor_directive(LexInfo *lexinfo);

//Check if token is keyword or identifer//
Status identify_keyword_or_identifer(LexInfo *lexinfo);

//Check token is keyword or not//
Status identify_keyword(LexInfo *lexinfo);

//Checking the literals//
Status identify_literals(LexInfo *lexinfo);

//Identifying the operators//
Status identify_operators(LexInfo *lexinfo);

Status check_keyword(LexInfo *lexinfo);

#endif