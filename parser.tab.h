/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_PARSER_TAB_H_INCLUDED
# define YY_YY_PARSER_TAB_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    YYEOF = 0,                     /* "end of file"  */
    YYerror = 256,                 /* error  */
    YYUNDEF = 257,                 /* "invalid token"  */
    ID = 258,                      /* ID  */
    PARAMETER = 259,               /* PARAMETER  */
    STRING_LITERAL = 260,          /* STRING_LITERAL  */
    INTEGER = 261,                 /* INTEGER  */
    TRUE_KW = 262,                 /* TRUE_KW  */
    FALSE_KW = 263,                /* FALSE_KW  */
    REAL_LITERAL = 264,            /* REAL_LITERAL  */
    CHARACTER = 265,               /* CHARACTER  */
    BOOL = 266,                    /* BOOL  */
    CHAR = 267,                    /* CHAR  */
    INT = 268,                     /* INT  */
    REAL = 269,                    /* REAL  */
    STRING = 270,                  /* STRING  */
    INT_PTR = 271,                 /* INT_PTR  */
    CHAR_PTR = 272,                /* CHAR_PTR  */
    REAL_PTR = 273,                /* REAL_PTR  */
    IF = 274,                      /* IF  */
    ELIF = 275,                    /* ELIF  */
    ELSE = 276,                    /* ELSE  */
    WHILE = 277,                   /* WHILE  */
    FOR = 278,                     /* FOR  */
    DO = 279,                      /* DO  */
    VAR = 280,                     /* VAR  */
    TYPE = 281,                    /* TYPE  */
    RETURN = 282,                  /* RETURN  */
    RETURNS = 283,                 /* RETURNS  */
    NULL_KW = 284,                 /* NULL_KW  */
    BEGIN_KW = 285,                /* BEGIN_KW  */
    END = 286,                     /* END  */
    DEF = 287,                     /* DEF  */
    CALL = 288,                    /* CALL  */
    AND = 289,                     /* AND  */
    NOT = 290,                     /* NOT  */
    OR = 291,                      /* OR  */
    EQ = 292,                      /* EQ  */
    NE = 293,                      /* NE  */
    GE = 294,                      /* GE  */
    LE = 295,                      /* LE  */
    UMINUS = 296                   /* UMINUS  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 15 "parser.y"

    int intval;
    double realval;
    char charval;
    char* strval;
    ASTNode* node;

#line 113 "parser.tab.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_PARSER_TAB_H_INCLUDED  */
