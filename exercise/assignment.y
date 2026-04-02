%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tab.h"

extern FILE * yyin;
extern int yylineno;
extern Var* var_list;
int yylex();
void yyerror(char* msg);

%}

%union
{
	int num;
	char *str;
}

%left EQ NE
%left LT LE GT GE
%left '+' '-'
%left '*' '/'

%right '='

%token <num> INTEGER
%token <str> IDENTIFIER
%token LT LE GT GE EQ NE
%token IF

%type <num> expression
%type <num> assignment
%type <num> statement_list statement if_statement assignment_list block

%%

start: statement_list
{
	print_var(var_list);
}
;

statement_list: 
| statement_list statement
;

statement: assignment_list ';'
| if_statement
;

assignment_list: assignment
| assignment_list assignment
;

assignment:IDENTIFIER '=' assignment
{
	set_var($1, $3);
	$$ = $3;
}
| IDENTIFIER '=' expression
{
	$$ = $3;
	set_var($1, $3);
}
;

if_statement: IF '(' expression ')' block
{
        if ($3) {        
            $$ = $5;
        } 
		else {
            $$ = 0; 
        }
}
;

block: '{' statement_list '}'
{
	$$ = $2;
}
;

expression: INTEGER  			{  $$ = $1;  }
| expression '+' expression		{  $$ = $1 + $3;  }
| expression '-' expression  	{  $$ = $1 - $3;  }
| expression '*' expression  	{  $$ = $1 * $3;  }
| expression '/' expression  	{  $$ = $1 / $3;  }
| '(' expression ')'  			{  $$ = $2;  }
| IDENTIFIER {  $$ = get_var($1);  }
| expression LT expression		{  if($1 < $3) $$ = 1; else $$ = 0;  }
| expression GT expression		{  if($1 > $3) $$ = 1; else $$ = 0;  }
| expression LE expression		{  if($1 <= $3) $$ = 1; else $$ = 0;  }
| expression GE expression		{  if($1 >= $3) $$ = 1; else $$ = 0;  }
| expression EQ expression		{  if($1 == $3) $$ = 1; else $$ = 0;  }
| expression NE expression		{  if($1 != $3) $$ = 1; else $$ = 0;  }
;

%%
	
void yyerror(char* msg) 
{
	printf("%s: line %d\n", msg, yylineno);
	exit(0);
}

int main(int argc, char *argv[]) 
{
	if(argc!=2) {
		printf("usage: %s filename\n", argv[0]);
		exit(0);
	}			

	if( (yyin=fopen(argv[1], "r")) ==NULL )
	{
		printf("open file %s failed\n", argv[1]);
		exit(0);
	}

	yyparse();

	fclose(yyin);
	return 0;
}

