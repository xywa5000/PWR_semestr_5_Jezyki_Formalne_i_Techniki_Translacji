%{
#include <iostream>
#include <fstream>
#include <cstdio>
#include <vector>
#include <memory>

#include "inout.hpp"
#include "ast_tree.hpp"
#include "semantic_analyser.hpp"
#include "memory_allocator.hpp"
#include "memory_array.hpp"
#include "code_generator.hpp"

extern int yylex();
extern FILE *yyin;
extern int yylineno;
extern char* yytext;

ProgramNode * root;
Memory * memory = new Memory();
SemanticAnalyser * analyser = new SemanticAnalyser();
MemoryArray * memory_array = new MemoryArray();
CodeGenerator * generator = new CodeGenerator();
bool syntax_error = false;

void yyerror(const char *s) {
    std::cerr << "\x1b[31mERROR:\x1b[0m at line " << yylineno << ": " << s << std::endl;
    syntax_error = true;
}

%}


%union {
    
    std::string* pidentifier;
    long long num;
    ProgramNode* program_node;
    ProceduresNode* procedures_node;
    MainNode* main_node;
    ProcedureNode* procedure_node;
    ExpressionNode* expression_node;
    ConditionNode* condition_node;
    CommandsNode* commands_node;
    CommandNode* command_node;
    ProcedureHeadNode* procedure_head;
    ProcedureCallNode* procedure_call;
    ProcedureCallArguments* proc_arg;
    ArgumentsNode* args_node;
    DeclarationsNode* decl_node;
    IdentifierNode* identifier_node;
    void* ptr;
}



%token <pidentifier> pidentifier
%token <num> num
%token PROCEDURE PROGRAM IS BEGINS END IF THEN ELSE ENDIF WHILE DO ENDWHILE FOR FROM TO DOWNTO ENDFOR REPEAT UNTIL READ WRITE ADD SUB DIV MOD MUL EQ NEQ GE LE LEQ GEQ ASSIGN T ERROR
%type <program_node> program_all
%type <procedures_node> procedures
%type <main_node> main
%type <expression_node> expression value
%type <condition_node> condition
%type <commands_node> commands
%type <command_node> command
%type <procedure_head> proc_head
%type <procedure_call> proc_call
%type <proc_arg> args
%type <args_node> args_decl
%type <decl_node> declarations
%type <identifier_node> identifier

%%

program_all: procedures main
            {
                root = new ProgramNode();
                root->addProcedures($1);
                root->addMain($2);
            }
            ;

procedures: /* empty */
            {
                $$ = new ProceduresNode();

            }
          | procedures PROCEDURE proc_head IS declarations BEGINS commands END
            {
                $1->procedures.push_back(new ProcedureNode($3,$5,$7));
                $$ = $1;
            }
          | procedures PROCEDURE proc_head IS BEGINS commands END
            {
                $1->procedures.push_back(new ProcedureNode($3,nullptr,$6));
                $$= $1;
            }
          ;

main: PROGRAM IS declarations BEGINS commands END
      {
          $$ = new MainNode($3,$5);
      }
    | PROGRAM IS BEGINS commands END
      {
          $$ = new MainNode(nullptr,$4);
      }
    ;

commands: commands command
          {   
              $1->body.push_back($2);
              $$ = $1;
          }
        | command
          {
              $$ = new CommandsNode();
              $$->body.push_back($1);
          }
        ;

command: identifier ASSIGN expression ';'
         {
            $$ = new AssignmentNode($1,$3);
         }
       | IF condition THEN commands ELSE commands ENDIF
         {
            $$ = new IfNode($2,$4,$6);
         }
       | IF condition THEN commands ENDIF
         {
            $$ = new IfNode($2,$4,nullptr);
         }
       | WHILE condition DO commands ENDWHILE
         {
            $$ = new WhileNode($2,$4);
         }
       | REPEAT commands UNTIL condition ';'
         {
            $$ = new RepeatUntilNode($4,$2);
         }
       |  FOR pidentifier FROM value TO value DO commands ENDFOR
         {
            $$ = new ForUpNode($2,$4,$6,$8);
         }
       |  FOR pidentifier FROM value DOWNTO value DO commands ENDFOR
         {
            $$ = new ForDownNode($2,$4,$6,$8);
         }
       | proc_call ';'
         {
            $$ = $1;
         }
       | READ identifier ';'
         {
            $$ = new ReadNode($2);
         }
       | WRITE value ';'
         {
            $$ = new WriteNode($2);
         }
       ;

proc_head: pidentifier '(' args_decl ')'
           {
                $$ = new ProcedureHeadNode($1, $3);
           }
           ;

proc_call: pidentifier '(' args ')'
           {
              $$ = new ProcedureCallNode($1, $3); 
           }
           ;

declarations: declarations ',' pidentifier
              {
                  $1->declarations.push_back(new DeclarationNode(new IdentifierNode($3),1,-1,0));
                  $$ = $1;
              }
            | declarations ',' pidentifier '[' num ':' num ']'
              { 
                  $1->declarations.push_back(new DeclarationNode(new IdentifierNode($3),$5,$7,1));
                  $$ = $1;
              }
            | declarations ',' pidentifier '[' SUB num ':' num ']'
              { 
                  $1->declarations.push_back(new DeclarationNode(new IdentifierNode($3),-$6,$8,1));
                  $$ = $1;
              }
            | declarations ',' pidentifier '[' SUB num ':' SUB num ']'
              { 
                  $1->declarations.push_back(new DeclarationNode(new IdentifierNode($3),-$6,-$9,1));
                  $$ = $1;
              }
            | pidentifier
              {
                  $$ = new DeclarationsNode();
                  $$->declarations.push_back(new DeclarationNode(new IdentifierNode($1),1,-1,0));
              }
            | pidentifier '[' num ':' num ']'
              {
                  $$ = new DeclarationsNode();
                  $$->declarations.push_back(new DeclarationNode(new IdentifierNode($1),$3,$5,1));
              }
            | pidentifier '[' SUB num ':' num ']'
              {
                  $$ = new DeclarationsNode();
                  $$->declarations.push_back(new DeclarationNode(new IdentifierNode($1),-$4,$6,1));
              }
            | pidentifier '[' SUB num ':' SUB num ']'
              {
                  $$ = new DeclarationsNode();
                  $$->declarations.push_back(new DeclarationNode(new IdentifierNode($1),-$4,-$7,1));
              }
            ;

args_decl: args_decl ',' pidentifier
           {
              $1->arguments.push_back(new ArgumentNode($3,false));
              $$ = $1;
           }
         | args_decl ',' T pidentifier
           {
              $1->arguments.push_back(new ArgumentNode($4,true));
              $$ = $1;
           }
         | pidentifier
           {
              $$ = new ArgumentsNode();
              $$->arguments.push_back(new ArgumentNode($1,false));
           }
         | T pidentifier
           {
              $$ = new ArgumentsNode();
              $$->arguments.push_back(new ArgumentNode($2,true));
           }
         ;

args: args ',' pidentifier
      {
          $1->args.push_back(new IdentifierNode($3));
          $$ = $1;
      }
    | pidentifier
      {
          $$ = new ProcedureCallArguments();
          $$->args.push_back(new IdentifierNode($1));
      }
    ;

expression: value
            {
                $$ = $1;
            }
          | value ADD value
            {
                $$ = new BinaryExpressionNode($1,$3,"+");
            }
          | value SUB value
            {
                $$ = new BinaryExpressionNode($1,$3,"-");
            }
          | value MUL value
            {
                $$ = new BinaryExpressionNode($1,$3,"*");
            }
          | value DIV value
            {
                $$ = new BinaryExpressionNode($1,$3,"/");
            }
          | value MOD value
            {
                $$ = new BinaryExpressionNode($1,$3,"%");
            }
          ;

condition: value EQ value
           {
              $$ = new ConditionNode($1,$3,"=");
           }
         | value NEQ value
           {
              $$ = new ConditionNode($1,$3,"!=");
           }
         | value GE value
           {
              $$ = new ConditionNode($1,$3,">");
           }
         | value LE value
           {
              $$ = new ConditionNode($1,$3,"<");
           }
         | value GEQ value
           {
              $$ = new ConditionNode($1,$3,">=");
           }
         | value LEQ value
           {
              $$ = new ConditionNode($1,$3,"<=");
           }
         ;

value: num
       {
          $$ = new ValueNode($1);
       }
     | SUB num
       {
          $$ = new ValueNode(-$2);  // Obsługa unarnego minusa
       }
     | identifier
       {
          $$ = $1;
       }
     ;

identifier: pidentifier
            {
                $$ = new IdentifierNode($1);
            }
          | pidentifier '[' num ']'
            {
                $$ = new IdentifierNode($1, new ValueNode($3));
            }
          | pidentifier '[' SUB num ']'
            {
                $$ = new IdentifierNode($1, new ValueNode(-$4));
            }
          | pidentifier '[' pidentifier ']'
            {
                $$ = new IdentifierNode($1, new IdentifierNode($3));
            }
          ;

%%

bool runParser(){
    std::cout << "\x1b[34mParser is running...\x1b[0m" << std::endl;
    yyparse();
    if(syntax_error){return false;}
    std::cout << "\x1b[32mParsing completed.\x1b[0m" << std::endl << std::endl;
    return true;
}

int main(int argc, char** argv) {

    InOut * inout = new InOut(argc, argv);

    // Ustawiamy yyin na plik wejściowy
    yyin = inout->readCode();

    std::cout << std::endl << "\x1b[34mCompiler is running...\x1b[0m" << std::endl << std::endl;

    // Tworzenie drzewa AST
    if(!runParser()) {return 0;}
    if(root != nullptr && inout->print_details) { root->traverse(); }

    // Analiza sematyczna
    if(!analyser->runSemanticAnalyser(root, memory)) {return 0;}
    if(inout->print_details) { memory->printMemory(); }

    // Tworzenie tablicy pamięci
    memory_array->makeMemoryArray(memory);
    if(inout->print_details) { memory_array->printMemoryArray(); }

    // Generowanie kodu pośredniego
    generator->runCodeGenerator(root, memory_array);
    if(inout->print_details) { generator->printCode(); }

    // Generowanie kodu maszynowego
    generator->transformToFinal();
    if(inout->print_details) { generator->printFinalCode(); }

    // Zapisywanie kodu do pliku
    if(!inout->writeCode(generator->code_final)) {return -1;}
    return 0;
}