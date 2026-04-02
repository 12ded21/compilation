%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tac.h"

int yylex();
void yyerror(char* msg);

%}

%union
{
	char character;
	char *string;
	SYM *sym;
	TAC *tac;
	EXP	*exp;
	int num;
	INT_LIST *int_list;
}

%token INT CHAR EQ NE LT LE GT GE UMINUS IF ELSE WHILE FOR BREAK CONTINUE FUNC INPUT OUTPUT RETURN 
%token <string> INTEGER IDENTIFIER TEXT
%token <string> CHARACTER
%token STRUCT SWITCH CASE DEFAULT

%left EQ NE LT LE GT GE
%left '+' '-'
%left '*' '/'
%right UMINUS
%left FUNC
%left '.'

%type <tac> program external_declaration_list external_declaration function parameter_list variable_list statement assignment_statement return_statement if_statement while_statement for_statement call_statement block declaration_list declaration statement_list input_statement output_statement bc_statement struct_definition
%type <tac> case_list case_clause switch_statement
%type <exp> argument_list expression_list expression call_expression dim_exp_list
%type <sym> function_head struct_field_list struct_field
%type <num> var_type
%type <int_list> dim_def_list

%%

program : external_declaration_list
{
	tac_last=$1;
	tac_complete();
}
;

external_declaration_list : external_declaration
| external_declaration_list external_declaration
{
	$$=join_tac($1, $2);
}
;

var_type : INT { $$ = VAR_INT; }
| CHAR { $$ = VAR_CHAR; }
;

external_declaration : var_type IDENTIFIER '(' parameter_list ')' block 
{
	SYM *tmp_func = declare_func($2, $1);
	scope=0;
	TAC *body = do_func(tmp_func, $4, $6);
	$$ = body;
}
| function 
| struct_definition
 /* 全局变量暂时只设计int和char类型, 并且只定义一个变量 */
| var_type IDENTIFIER ';' 
{
	TAC *var = declare_var($2);
	$$ = declare_var_type(var, $1, NULL);
}
;

declaration : var_type variable_list ';'
{
	/* 写一个函数，将这个 variable_list 的所有变量的值都确定下来 */
	$$ = declare_var_type($2, $1, NULL);
}
| STRUCT IDENTIFIER variable_list ';'
{
	$$=declare_var_type($3, VAR_STRUCT, get_var($2));
}
;

variable_list : IDENTIFIER
{
	$$=declare_var($1);
}
| '*' IDENTIFIER
{
	$$=declare_ptr_var($2);
}
| IDENTIFIER dim_def_list
{
	TAC *tmp = declare_ptr_var($1);  /* 按照指针进行处理 */
	set_arr(tmp->a, $2);  /* 设置数组维数等因素 */
	$$ = tmp;
}               
| variable_list ',' IDENTIFIER
{
	$$=join_tac($1, declare_var($3));
}
| variable_list ',' '*' IDENTIFIER
{
	$$=join_tac($1, declare_ptr_var($4));
}
| variable_list ',' IDENTIFIER dim_def_list
{
	TAC *tmp = declare_ptr_var($3);  /* 按照指针进行处理 */
	set_arr(tmp->a, $4);  /* 设置数组维数等因素 */
	$$ = join_tac($1, tmp);
}   
;

dim_def_list: '[' INTEGER ']'
{
	$$ = link_dim(NULL, atoi($2));
}
| dim_def_list '[' INTEGER ']'
{
	$$ = link_dim($1, atoi($3));
}
;

function : function_head '(' parameter_list ')' block 
{
	$$=do_func($1, $3, $5);
	scope=0; /* Leave local scope. */
	sym_tab_local=NULL; /* Clear local symbol table. */
}
/*| error
{
	error("Bad function syntax");
	$$=NULL;
}*/
;

function_head : IDENTIFIER
{
	if(strcmp($1, "main") != 0) {
		yyerror("Non-main functions must declare return type int");
	}
	$$=declare_func($1, -1);
	scope=1; /* Enter local scope. */
	sym_tab_local=NULL; /* Init local symbol table. */
}
;

parameter_list : var_type IDENTIFIER
{
	TAC *tmp_para = declare_para($2);
	$$ = declare_var_type(tmp_para, $1, NULL);
}               
| parameter_list ',' var_type IDENTIFIER
{
	TAC *tmp_para = declare_para($4);
	$$ = declare_var_type(tmp_para, $3, NULL);
	$$=join_tac($1, tmp_para);
}               
|
{
	$$=NULL;
}
;

statement : assignment_statement ';'
| input_statement ';'
| output_statement ';'
| call_statement ';'
| return_statement ';'
| if_statement
| while_statement
| for_statement
| switch_statement
| bc_statement ';'
| block
/*| error
{
	error("Bad statement syntax");
	$$=NULL;
}*/
;

block : '{' declaration_list statement_list '}'
{
	$$=join_tac($2, $3);
}               
;

declaration_list        :
{
	$$=NULL;
}
| declaration_list declaration
{
	$$=join_tac($1, $2);
}
;

statement_list : statement
| statement_list statement
{
	$$=join_tac($1, $2);
}               
;

assignment_statement : IDENTIFIER '=' expression
{
	$$=do_assign(get_var($1), $3);
}
| '*' expression '=' expression
{
	$$=do_store($2, $4);
}
| IDENTIFIER dim_exp_list '=' expression
{
	EXP *addr = arr2ptr1(get_var($1), $2);
	$$=do_store(addr, $4);
}
| expression '.' IDENTIFIER '=' expression
{
    $$ = do_field_store($1, $3, $5);
}
| expression '.' IDENTIFIER dim_exp_list '=' expression
{
	$$ = do_field_array_store($1, $3, $4, $6);
}
;

dim_exp_list: '[' expression ']'  
{
	
	$$ = link_exp_dim(NULL, $2);
}
| dim_exp_list '[' expression ']'
{
	$$ = link_exp_dim($1, $3);
}
;

expression : expression '+' expression
{
	$$=do_bin(TAC_ADD, $1, $3);
}
| expression '-' expression
{
	$$=do_bin(TAC_SUB, $1, $3);
}
| expression '*' expression
{
	$$=do_bin(TAC_MUL, $1, $3);
}
| expression '/' expression
{
	$$=do_bin(TAC_DIV, $1, $3);
}
| '-' expression  %prec UMINUS
{
	$$=do_un(TAC_NEG, $2);
}
| expression EQ expression
{
	$$=do_cmp(TAC_EQ, $1, $3);
}
| expression NE expression
{
	$$=do_cmp(TAC_NE, $1, $3);
}
| expression LT expression
{
	$$=do_cmp(TAC_LT, $1, $3);
}
| expression LE expression
{
	$$=do_cmp(TAC_LE, $1, $3);
}
| expression GT expression
{
	$$=do_cmp(TAC_GT, $1, $3);
}
| expression GE expression
{
	$$=do_cmp(TAC_GE, $1, $3);
}
| '(' expression ')'
{
	$$=$2;
}               
| INTEGER
{
	$$=mk_exp(NULL, mk_const(atoi($1)), NULL);
}
| CHARACTER
{
	$$=mk_exp(NULL, mk_const((int)$1[1]), NULL);
	$$->ret->type = SYM_CHAR;
}
| IDENTIFIER
{
	$$=mk_exp(NULL, get_var($1), NULL);
}
| call_expression
{
	$$=$1;
}
| '&' expression  %prec UMINUS
{
	if($2->ret->origin_addr_exp == NULL)
		$$=do_addr(TAC_ADDR, $2);
	else
		$$=$2->ret->origin_addr_exp;
}
| '*' expression  %prec UMINUS
{
	$$=do_deref(TAC_LOAD, $2);
}
| IDENTIFIER dim_exp_list
{
	EXP *tmp = arr2ptr1(get_var($1), $2); /* 将数组表达式转换为指针表达式 */
	SYM *tmp_sym = get_var($1);
	if(tmp_sym->var_type == VAR_STRUCT)
		$$ = tmp;
	else
		$$=do_deref(TAC_LOAD, tmp);
}
| expression '.' IDENTIFIER
{
	$$ = do_field_access($1, $3);
}
| expression '.' IDENTIFIER dim_exp_list
{
	$$ = do_field_array_access($1, $3, $4);
}              
/*| error
{
	error("Bad expression syntax");
	$$=mk_exp(NULL, NULL, NULL);
}*/
;

argument_list           :
{
	$$=NULL;
}
| expression_list
;

expression_list : expression
|  expression_list ',' expression
{
	$3->next=$1;
	$$=$3;
}
;

input_statement : INPUT IDENTIFIER
{
	$$=do_input(get_var($2));
}
;

output_statement : OUTPUT IDENTIFIER
{
	$$=do_output(get_var($2));
}
| OUTPUT TEXT
{
	$$=do_output(mk_text($2));
}
;

return_statement : RETURN expression
{
	TAC *t=mk_tac(TAC_RETURN, $2->ret, NULL, NULL);
	t->prev=$2->tac;
	$$=t;
}               
;

if_statement : IF '(' expression ')' block
{
	$$=do_if($3, $5);
}
| IF '(' expression ')' block ELSE block
{
	$$=do_test($3, $5, $7);
}
;

while_statement : WHILE '(' expression ')' {
	push_label(&continue_stack, next_label++);
	push_label(&break_stack, next_label++);
} block
{
	$$=do_while($3, $6);
	pop_label(&continue_stack);
	pop_label(&break_stack);
}               
;

for_statement : FOR '(' assignment_statement ';' expression ';' assignment_statement ')' {
	push_label(&continue_stack, next_label++);
	push_label(&break_stack, next_label++);
} block
{
	$$=do_for($3, $5, $7, $10);
	pop_label(&continue_stack);
	pop_label(&break_stack);
}
;

switch_statement : SWITCH '(' expression ')'
{
	push_label(&break_stack, next_label++);
}'{' case_list '}'
{	
	$$ = do_switch($3,$7);
	pop_label(&break_stack);
}

case_list : case_list case_clause
{
	$$ = join_tac($1, $2);
}
| case_clause

case_clause : CASE INTEGER ':' statement_list
{
	TAC *t = mk_tac(TAC_CASE, mk_const(atoi($2)), NULL, NULL);
	t->case_body = $4; /* store body */
	$$ = t;
}
| DEFAULT ':' statement_list
{
	TAC *t = mk_tac(TAC_DEFAULT, NULL, NULL, NULL);
	t->case_body = $3;
	$$ = t;
}

bc_statement : BREAK
{
	$$=do_break();
}
| CONTINUE
{
	$$=do_continue();
}
;

call_statement : IDENTIFIER '(' argument_list ')'
{
	$$=do_call($1, $3);
}
;

call_expression : IDENTIFIER '(' argument_list ')'
{
	$$=do_call_ret($1, $3);
}
;

/* 结构体的相关定义 */
struct_definition: STRUCT IDENTIFIER '{' struct_field_list '}' ';'
{
    $$ = declare_struct($2, $4); /* $4 表示字段的临时链表，由下面的 struct_field_list 构造 */
}
;

struct_field_list : struct_field_list struct_field
{ 
	$$ = join_field_list($1, $2); 
}
| struct_field
;

struct_field : var_type IDENTIFIER ';'
{
    $$ = mk_field_sym($2, $1); /* mk_field_sym 不会插入全局符表 */
}
| var_type '*' IDENTIFIER ';'
{
	$$ = mk_field_ptr_sym($3, $1); /* mk_field_ptr_sym 不会插入全局符表 */
} 
| var_type IDENTIFIER '[' INTEGER ']' ';'
{
	$$ = mk_field_array_sym($2, $1, atoi($4)); /* mk_field_array_sym 不会插入全局符表 */	
}
| STRUCT IDENTIFIER IDENTIFIER ';'
{
	$$ = mk_field_struct_sym($3, get_var($2)); /* mk_field_struct_sym 不会插入全局符表 */
}
| STRUCT IDENTIFIER IDENTIFIER '[' INTEGER ']' ';'
{
	$$ = mk_field_struct_array_sym($3, get_var($2), atoi($5)); /* mk_field_struct_array_sym 不会插入全局符表 */
}
;


%%

void yyerror(char* msg) 
{
	fprintf(stderr, "%s: line %d\n", msg, yylineno);
	exit(0);
}
