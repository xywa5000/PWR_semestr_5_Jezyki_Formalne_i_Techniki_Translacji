%{
#include <iostream>
#include "calc_parser.hpp"
int yylex();
%}

%option noyywrap

p_newline    (\r\n)|\n

%%

[ \t]                           {}
\\{p_newline}                   {}
^#(.|\\{p_newline})*{p_newline} {}

[0-9]+ {
    ECHO;
    yylval.val = std::stoll(yytext);
    return NUMBER;
}

\(          { ECHO; return '('; }
\)          { ECHO; return ')'; }
\+          { ECHO; return '+'; }
\-          { ECHO; return '-'; }
\*          { ECHO; return '*'; }
\/          { ECHO; return '/'; }
\^          { ECHO; return '^'; }
help        { ECHO; return HELP; }
set_order   { ECHO; return SET_ORDER; }
{p_newline} { ECHO; return EOL; }
exit        { ECHO; return EXIT; }
.           { ECHO; return SYNTAX_ERROR; }

%%
