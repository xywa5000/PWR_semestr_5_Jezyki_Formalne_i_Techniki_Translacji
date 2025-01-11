%option noyywrap
%option yylineno

%{

// #includes

%}

IDENTIFIER              [_a-z]
DIGIT                   [0-9]
PUNCT                   [\(\)\:\;\[\],]

%x COMMENT

%%
"PROCEDURE"             { return PROCEDURE; }
"IS"                    { return IS;}
"BEGIN"                 { return BEGIN; }
"END"                   { return END; }
"PROGRAM"               { return PROGRAM; }

"READ"                  { return READ; }
"WRITE"                 { return WRITE; }

"IF"                    { return IF; }
"THEN"                  { return THEN; }
"ELSE"                  { return ELSE; }
"ENDIF"                 { return ENDIF; }

"WHILE"                 { return WHILE; }
"DO"                    { return DO; }
"ENDWHILE"              { return ENDWHILE; }

"FOR"                   { return FOR; }
"FROM"                  { return FROM; }
"TO"                    { return TO; }
"DOWNTO"                { return DOWNTO; }
"DO"                    { return DO; }
"ENDFOR"                { return ENDFOR; }

"REPEAT"                { return REPEAT; }
"UNTIL"                 { return UNTIL; }

"T"                     { return T; }

":="                    { return ASSIGN; }

"="                     { return EQ; }
"!="                    { return NEQ; }
"<"                     { return LT; }
">"                     { return GT; }
"<="                    { return LEQ; }
">="                    { return GEQ; }

"+"                     { return ADD; }
"-"                     { return SUB; }
"/"                     { return DIV; }
"%"                     { return MOD; }
"*"                     { return MUL; }
{IDENTIFIER}+           { 
                            yylval.pidentifier = new std::string(yytext);
                            return pidentifier;
                        }
{DIGIT}+                { yylval.num = std::stoll(yytext); return num; }
{PUNCT}                 { return yytext[0]; }

"#"                     { BEGIN(COMMENT); }
<COMMENT>\n             { BEGIN(INITIAL); }
<COMMENT>.              { }

[ \t\r\n]+              { /*ignore whitespaces*/ }
.                       { return ERROR; }
%%