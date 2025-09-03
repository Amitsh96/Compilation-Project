%{
#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "ast.h"
#include "parser.tab.h"

extern YYSTYPE yylval;
%}

%option noyywrap yylineno

%%

#->([^<]|<[^-]|-[^>])*<-#   { }

"bool"          { return BOOL; }
"char"          { return CHAR; }
"int"           { return INT; }
"real"          { return REAL; }
"string"        { return STRING; }
"int*"          { return INT_PTR; }
"char*"         { return CHAR_PTR; }
"real*"         { return REAL_PTR; }
"if"            { return IF; }
"elif"          { return ELIF; }
"else"          { return ELSE; }
"while"         { return WHILE; }
"for"           { return FOR; }
"do"            { return DO; }
"var"           { return VAR; }
"type"          { return TYPE; }
"return"        { return RETURN; }
"returns"       { return RETURNS; }
"null"          { return NULL_KW; }
"begin"         { return BEGIN_KW; }
"end"           { return END; }
"def"           { return DEF; }
"defmain"       { 
    unput('n'); unput('i'); unput('a'); unput('m'); 
    return DEF; 
}
"def_main_"     { 
    unput('_'); unput('n'); unput('i'); unput('a'); unput('m'); unput('_'); 
    return DEF; 
}
"_def_main"     { 
    unput('_'); unput('n'); unput('i'); unput('a'); unput('m'); unput('_'); 
    return DEF; 
}
"call"          { return CALL; }
"and"           { return AND; }
"not"           { return NOT; }
"or"            { return OR; }
"TRUE"          { yylval.intval = 1; return TRUE_KW; }
"FALSE"         { yylval.intval = 0; return FALSE_KW; }

"/"             { return '/'; }
"="             { return '='; }
"=="            { return EQ; }
">"             { return '>'; }
">="            { return GE; }
"<"             { return '<'; }
"<="            { return LE; }
"-"             { return '-'; }
\xe2\x80\x93    { return '-'; }
"!="            { return NE; }
"! ="           { return NE; }
"+"             { return '+'; }
"*"             { return '*'; }
"&"             { return '&'; }

"("             { return '('; }
")"             { return ')'; }
"["             { return '['; }
"]"             { return ']'; }
"{"             { return '{'; }
"}"             { return '}'; }
";"             { return ';'; }
":"             { return ':'; }
","             { return ','; }
"|"             { return '|'; }

[0-9]+                          { yylval.intval = atoi(yytext); return INTEGER; }
0[xX][0-9A-Fa-f]+              { yylval.intval = (int)strtol(yytext, NULL, 16); return INTEGER; }
[0-9]*\.[0-9]+([eE][+-]?[0-9]+)?   { yylval.realval = atof(yytext); return REAL_LITERAL; }
[0-9]+[eE][+-]?[0-9]+          { yylval.realval = atof(yytext); return REAL_LITERAL; }
'([^'\\]|\\.)'                 { yylval.charval = yytext[1]; return CHARACTER; }
\xe2\x80\x98.\xe2\x80\x99      { yylval.charval = yytext[3]; return CHARACTER; }
\"([^\"\\]|\\.)*\"             { 
    yylval.strval = malloc(strlen(yytext) + 1); 
    strcpy(yylval.strval, yytext); 
    return STRING_LITERAL; 
}

par[1-9][0-9]*                 { 
    yylval.strval = malloc(strlen(yytext) + 1); 
    strcpy(yylval.strval, yytext); 
    return PARAMETER; 
}

[a-zA-Z_][a-zA-Z0-9_]*         { 
    yylval.strval = malloc(strlen(yytext) + 1); 
    strcpy(yylval.strval, yytext); 
    return ID; 
}

[ \t\r]+                       { }
\n                             { yylineno++; }

.                              { return yytext[0]; }

%%