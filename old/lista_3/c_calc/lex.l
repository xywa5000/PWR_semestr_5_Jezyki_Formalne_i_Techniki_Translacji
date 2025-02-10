%option noyywrap
%option yylineno
%{
    /* Definition section */
    #include "gram.tab.h"
    extern int yylval;
    int yylex();
%}

NUMBER         [0-9]+(\.[0-9]+)?

%%
^"#".*"\n"      {}
[ \t]           {}
{NUMBER}        { yylval = atol(yytext); return NUM; }
"+"             { return ADD; }
"-"             { return SUB; }
"*"             { return MUL; }
"/"             { return DIV; }
"%"				{ return MOD; }
"^"             { return POW; }
"("				{ return LBR; }
")"				{ return RBR; }
"\\\n"          {}
"\n"            { return END; }
.               { return ERROR; }
%%

