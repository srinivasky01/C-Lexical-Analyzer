#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include "type.h"
#include "lexical.h"

Status read_and_validate_args(char*argv[],LexInfo *lexinfo)
{
    //VALIDATE THE EXTENSION //
    char *extn = strrchr(argv[1], '.');

    if(extn==NULL || (strcmp(extn,".c")!=0)){
        printf("File must have .c Extension\n");
        return e_failure;
    }
    lexinfo->file_name = argv[1]; //storing the file name in structure member //

    //Opening the file in read mode //
    lexinfo->fptr = fopen(lexinfo->file_name,"r");
    if(lexinfo->fptr==NULL)
    {
        printf("File not opened\n");
        return e_failure;
    }
    printf("OPEN\t:%s : Success\n",lexinfo->file_name);

    return e_success;
}

Status do_lexical_analysis(LexInfo *lexinfo){

    if(get_next_character(lexinfo)==e_failure)
    return e_failure;

    while(lexinfo->ch != EOF)
    {
        if(identify_token(lexinfo)==e_failure){
            printf("Invalid token\n");
            return e_failure;
        }
    }
    printf("\nParsing\t: %s  :Done\n",lexinfo->file_name);
    return e_success;
}

Status get_next_character(LexInfo *lexinfo)
{
    //GET THE NEXT CHARACTER//
    lexinfo->ch = fgetc(lexinfo->fptr);
    if(lexinfo->ch == EOF)
    return e_failure;

    return e_success;
}

Status identify_token(LexInfo *lexinfo)
{
    //Preproccessor directive//
    if(lexinfo->ch=='#')
    {
        if(identify_preprocessor_directive(lexinfo)==e_failure){
            printf("Invalid Preprocessor Directive\n");
            return e_failure;
        }
    }
    //Keyword /Identifer /
 /* else if((isdigit(lexinfo->ch)) || (lexinfo->ch=='_'))
    {
        if(identify_preprocessor_directive(lexinfo)==e_failure){
            printf("Invalid Keyword or Identifier\n");
            return e_failure;
        }
    } */
   // Keyword / Identifier
else if(isalpha(lexinfo->ch) || lexinfo->ch == '_')
{
    if(identify_keyword_or_identifer(lexinfo)==e_failure)
    {
        printf("Invalid Keyword or Identifier\n");
        return e_failure;
    }
}

    //int / float / char / string literals //
    else if(isdigit(lexinfo->ch)||(lexinfo->ch=='.') || (lexinfo->ch=='\'')||(lexinfo->ch=='"')){
        if(identify_literals(lexinfo)==e_failure){
            printf("Invalid Operator\n");
            return e_failure;
        }
        }
    // Operators + barckets ; //
    else if(lexinfo->ch != ' ' && lexinfo->ch != '\n' && lexinfo->ch != '\t' && lexinfo->ch != '#')
    {
        if(identify_operators(lexinfo)==e_failure){
            printf("Invalid Opeartor\n");
            return e_failure;
        }
    }

    else
    get_next_character(lexinfo);

    return e_success;
}

Status identify_preprocessor_directive(LexInfo *lexinfo)
{
    int i=0;
    lexinfo->token[i++] = lexinfo->ch; // Storing the # 

    if(get_next_character(lexinfo)==e_failure)
    return e_failure;

    //Storing the complete preproccsor directive //
    while(lexinfo->ch != '\n')
    {
        lexinfo->token[i++] = lexinfo->ch; //STORING THE CHARACTERS //

        if(get_next_character(lexinfo)==e_failure) //GETTING THE NEXT CHARACTERS//
        return e_failure;
    }
    lexinfo->token[i] = '\0';

    //Validate the preproccesor directive//
    if(strncmp(lexinfo->token,"#include",8)==0||strncmp(lexinfo->token,"#define",7) == 0 ||
    strncmp(lexinfo->token,"#ifndef",7) ||strncmp(lexinfo->token,"#endif",6) == 0 ||
    strncmp(lexinfo->token,"#if",3) == 0 ||strncmp(lexinfo->token,"#else",5) == 0)
    {
        printf("Preprocessor Directive\t:\t%s\n",lexinfo->token);

        if(get_next_character(lexinfo)==e_failure) //GET THE NEXT CHARCATER //
        return e_failure;
    }
    return e_success;
}

Status identify_keyword_or_identifer(LexInfo *lexinfo)
{
    int i=0;
    //GETTING AND STORING ALL CHARCTER IN TOKEN //
    while((isalpha(lexinfo->ch))||(isdigit(lexinfo->ch))||(lexinfo->ch=='_'))
    {
        lexinfo->token[i++]=lexinfo->ch; // Storing charcter in token//

        if(get_next_character(lexinfo)==e_failure) //GETTING NEXT CHARCTERS//
        {
            return e_failure;
        }
    }
    lexinfo->token[i]='\0';

    //Checking whether token is Keyword //
    if(check_keyword(lexinfo)==e_success)
    printf("Keyword\t\t\t:\t%s\n",lexinfo->token);
    else
    printf("Identifier\t\t:\t%s\n",lexinfo->token);

    return e_success;
}

Status check_keyword(LexInfo *lexinfo)
{
    //Check whether token is keyword or not //
    if((strcmp(lexinfo->token,"char")==0)||
    (strcmp(lexinfo->token,"short") == 0) ||
        (strcmp(lexinfo->token,"int") == 0) ||
        (strcmp(lexinfo->token,"float") == 0) ||
        (strcmp(lexinfo->token,"double") == 0) ||
        (strcmp(lexinfo->token,"long") == 0) ||
        (strcmp(lexinfo->token,"void") == 0) ||
        (strcmp(lexinfo->token,"signed") == 0) ||
        (strcmp(lexinfo->token,"unsigned") == 0) ||
        (strcmp(lexinfo->token,"if") == 0) ||
        (strcmp(lexinfo->token,"else") == 0) ||
        (strcmp(lexinfo->token,"switch") == 0) ||
        (strcmp(lexinfo->token,"case") == 0) ||
        (strcmp(lexinfo->token,"default") == 0) ||
        (strcmp(lexinfo->token,"for") == 0) ||
        (strcmp(lexinfo->token,"while") == 0) ||
        (strcmp(lexinfo->token,"do") == 0) ||
        (strcmp(lexinfo->token,"break") == 0) ||
        (strcmp(lexinfo->token,"continue") == 0) ||
        (strcmp(lexinfo->token,"return") == 0) ||
        (strcmp(lexinfo->token,"auto") == 0) ||
        (strcmp(lexinfo->token,"register") == 0) ||
        (strcmp(lexinfo->token,"static") == 0) ||
        (strcmp(lexinfo->token,"extern") == 0) ||
        (strcmp(lexinfo->token,"struct") == 0) ||
        (strcmp(lexinfo->token,"union") == 0) ||
        (strcmp(lexinfo->token,"enum") == 0) ||
        (strcmp(lexinfo->token,"typedef") == 0) ||
        (strcmp(lexinfo->token,"const") == 0) ||
        (strcmp(lexinfo->token,"volatile") == 0) ||
        (strcmp(lexinfo->token,"goto") == 0) ||
        (strcmp(lexinfo->token,"sizeof") == 0))
        {
            return e_success;
        }
        return e_failure;
}

Status identify_literals(LexInfo *lexinfo)
{
    int i=0;
    int dec_count =0;
    //int /float literals//
    if(isdigit(lexinfo->ch)){

        while(isdigit(lexinfo->ch)||(lexinfo->ch=='.')){
            if(lexinfo->ch=='.')
            dec_count++;
           lexinfo->token[i++]=lexinfo->ch;

           if(get_next_character(lexinfo)==e_failure){
            printf("Invalid int/float literals\n");
            return e_failure;
           }
        }
        lexinfo->token[i]='\0';
        if(dec_count>0)
        printf("Float Literals\t\t:\t%s\n",lexinfo->token);
    else
        printf("Integer Literal\t\t:\t%s\n",lexinfo->token);
    }
    
    //STRING LITERAL//
    else if(lexinfo->ch=='"')
    {
        lexinfo->token[i++] = lexinfo->ch; //Storing starting "(double quote)
        if(get_next_character(lexinfo)==e_failure)
        return e_failure;

        while(lexinfo->ch!='"')
        {
            lexinfo->token[i++]=lexinfo->ch;

            if(get_next_character(lexinfo)==e_failure) {
                printf("Invalid String Literals\n");
                return e_failure;
            }
        }
        lexinfo->token[i++] = lexinfo->ch; // storing the last quote of the string //

        if(get_next_character(lexinfo)==e_failure)
        return e_failure;
        
        lexinfo->token[i]='\0';
        printf("String Literal\t\t:\t%s\n",lexinfo->token);
    } 

    //CHARCTER LITERALS //
    else if(lexinfo->ch== '\'')
    {
        lexinfo->token[i++]=lexinfo->ch; //Storing starting '(single quote)

        if(get_next_character(lexinfo)==e_failure)
        return e_failure;

        while(lexinfo->ch !='\'')
        {
            lexinfo->token[i++] = lexinfo->ch;
            if(get_next_character(lexinfo)==e_failure)
            {
                printf("Invalid Charcter Literal\n");
                return e_failure;
            }
        }
        lexinfo->token[i++]=lexinfo->ch;

        if(get_next_character(lexinfo)==e_failure)
        return e_failure;

        lexinfo->token[i++]='\0';

        printf("Charcter Literal\t:\t%s\n",lexinfo->token);
    }
    else{
        printf("Invalid literal\n");
        return e_failure;
    }

    return e_success;
}

Status identify_operators(LexInfo *lexinfo)
{
    char op_buffer[4]= {'\0'}; //Buffer string with all 4 character as NULL//
    char operator[] = "+-*/%=<>!&|^~?:(){}[];,.";

    op_buffer[0]=lexinfo->ch; // Storing first character in buffer string //
    get_next_character(lexinfo);

   if((lexinfo->ch == '=') || (lexinfo->ch==op_buffer[0])||
    (op_buffer[0]== '-' && lexinfo->ch == '>')) 
  /* Check whether an char is = then the operators become like += -= *= like that or 
    when both the one charc and sec ch is equal like == ++ -- && in the thrid condition like 
    check  an arrow operator */
    {
        op_buffer[1] = lexinfo->ch; //Storing second string in buffer string //
        get_next_character(lexinfo);

         if((op_buffer[0] == '<' || op_buffer[0] == '>') &&
           (op_buffer[0] == op_buffer[1]))
           // Check whether the operator start with two identical < or > characters//
        {
            get_next_character(lexinfo);

            if(lexinfo->ch == '='){
                //C also supports three character opreands like <<= ,  >>= like this //
                op_buffer[2] = lexinfo->ch;         // storing 3rd character in buffer string
            }
        }   
    }

    if(strchr(operator,op_buffer[0])){
        printf("Operator\t\t:\t%s\n",op_buffer);
        return e_success;
    }

    printf("Error :Invalid Opeartor\n");
    return e_failure;
    }
