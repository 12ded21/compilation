#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>
#include "tac.h"

/* global var */
int scope, next_tmp, next_label, bb_count;
SYM *sym_tab_global, *sym_tab_local;
TAC *tac_first, *tac_last;
LABEL *break_stack=NULL, *continue_stack=NULL;
BB *bb_first, *bb_last;
EDGE *bb_succ[BBMAX]; // 出边链表

void tac_init()
{
	// 表示当前是全局还是局部变量，0表示全局，1表示局部
	scope=0;
	// 全局变量的表头，记录全局变量符号表
	sym_tab_global=NULL;
	// 局部变量的表头，记录局部变量符号表
	sym_tab_local=NULL;	
	// 临时变量计数器
	next_tmp=0;
	// 标签计数器（跳转使用的标签）
	next_label=1;
}

void tac_complete()
{
	// 由于我们在生成三地址码时，是从后往前连接的，所以需要建立从前向后连接的边，生成双向链表。
	TAC *cur=NULL; 		/* Current TAC */
	// prev记录当前最后的一个TAC
	TAC *prev=tac_last; 	/* Previous TAC */

	while(prev != NULL)
	{
		prev->next=cur;
		cur=prev;
		prev=prev->prev;
	}

	tac_first = cur;
}

SYM *lookup_sym(SYM *symtab, char *name)
{
	SYM *t=symtab;

	while(t !=NULL)
	{
		if(strcmp(t->name, name)==0) break; 
		else t=t->next;
	}
	
	return t; /* NULL if not found */
}

void insert_sym(SYM **symtab, SYM *sym)
{
	// 头插法
	sym->next=*symtab; /* Insert at head */
	*symtab=sym;
}

// 创建一个新的符号表项
SYM *mk_sym(void)
{
	SYM *t;
	t=(SYM *)malloc(sizeof(SYM));
	return t;
}

// 创建一个变量，并插入到符号表中
SYM *mk_var(char *name)
{
	SYM *sym=NULL;

	// 如果是局部变量，找到这个变量，防止重复定义
	if(scope)  
		sym=lookup_sym(sym_tab_local,name);
	else
		sym=lookup_sym(sym_tab_global,name);

	/* var already declared */
	if(sym!=NULL)
	{
		error("variable already declared");
		return NULL;
	}

	/* var unseen before, set up a new symbol table node, insert_sym it into the symbol table. */
	sym=mk_sym();
	// 说明这个符号表示变量
	sym->type=SYM_VAR;
	// 记录这个变量的名字
	sym->name=name;
	// 记录这个变量所在的函数，由于不是函数，所以便宜搞成-1
	sym->offset=-1; /* Unset address */

	// 插入到符号表中
	if(scope)  
		insert_sym(&sym_tab_local,sym);
	else
		insert_sym(&sym_tab_global,sym);
	// print_sym(sym);
	return sym;
}

// 
TAC *join_tac(TAC *c1, TAC *c2)
{
	TAC *t;

	if(c1==NULL) return c2;
	if(c2==NULL) return c1;

	/* Run down c2, until we get to the beginning and then add c1 */
	// 前面是c1，后面是c2，把三地址码进行拼接。
	t=c2;
	while(t->prev !=NULL) {
		t=t->prev;
		// printf ("addr: %p\n", t);
	}

	t->prev=c1;
	return c2;
}

TAC *declare_var(char *name)
{
	TAC *cur = mk_tac(TAC_VAR,mk_var(name),NULL,NULL);
	cur->a->is_ptr = 0;
	return cur;
}

TAC *declare_ptr_var(char *name){
	TAC *cur = mk_tac(TAC_VAR,mk_var(name),NULL,NULL);
	cur->a->is_ptr = 1;
	return cur;
}

TAC *declare_var_type(TAC *var_list, int type, SYM *struct_sym) {
    TAC *cur = var_list;
    while(cur != NULL) {
        if((cur->op == TAC_VAR || cur->op == TAC_FORMAL) && cur->a != NULL) {
            cur->a->var_type = type;
            if(type == VAR_STRUCT) {
                if(struct_sym == NULL) {
                    error("struct type not found when declaring struct variable");
                } else {
                    cur->a->struct_type = struct_sym; 
				}
            }
		}
        cur = cur->prev;
    }
    return var_list;
}

int struct_size_bytes(SYM *struct_sym) {
    if(struct_sym == NULL) return 0;
    // 如果你在 declare_struct 保存了 total size 到 struct_sym->value 或 struct_sym->arr_size，
    // 这里取那字段；否则遍历字段链计算：
    if(struct_sym->value > 0) return struct_sym->value; /* 按 convention 存放总大小 */
    int total = 0;
	// printf("Size for struct %s:\n", struct_sym->name);
    for(SYM *f = struct_sym->struct_fields; f != NULL; f = f->struct_next) {
        f->offset = total;
		int fsize = 4;
		if(f->arr_size <= 0){
			fsize = val_size_bytes(f);
		}
		else {
			fsize = f->arr_size * elem_size_bytes(f);
		}
        total += fsize;
		// printf("  Field %s size: %d arr_size: %d is_ptr: %d var_type: %d\n", f->name, fsize, f->arr_size, f->is_ptr, f->var_type);
    }
    struct_sym->value = total; /* cache it */
    return total;
}

/* 返回某个符号对应元素的字节大小：
   - 指针占 4 字节
   - 整型占 4 字节
   - 字符占 1 字节
   - 结构体占其计算的大小
*/
int elem_size_bytes(SYM *s) {
    if (!s) return 4;
    if (s->var_type == VAR_CHAR) return 1;
    if (s->var_type == VAR_INT)  return 4;
    if (s->var_type == VAR_STRUCT && s->struct_type)
        return struct_size_bytes(s->struct_type);
    return 4;
}

int val_size_bytes(SYM *s) {
    if (!s) return 4;
    if (s->is_ptr) return 4; /* 任意类型指针 */
    if (s->var_type == VAR_CHAR) return 1;
    if (s->var_type == VAR_INT)  return 4;
    if (s->var_type == VAR_STRUCT && s->struct_type)
        return struct_size_bytes(s->struct_type);
    return 4;
}

TAC *mk_tac(int op, SYM *a, SYM *b, SYM *c)
{
	TAC *t=(TAC *)malloc(sizeof(TAC));

	t->next=NULL; /* Set these for safety */
	t->prev=NULL;
	t->op=op;
	t->a=a;
	t->b=b;
	t->c=c;

	return t;
}  

SYM *mk_label(char *name)
{
	SYM *t=mk_sym();

	t->type=SYM_LABEL;
	t->name=strdup(name);

	return t;
}  

TAC *do_func(SYM *func, TAC *args, TAC *code)
{
	TAC *tlist; /* The backpatch list */

	TAC *tlab; /* Label at start of function */
	TAC *tbegin; /* BEGINFUNC marker */
	TAC *tend; /* ENDFUNC marker */

	tlab=mk_tac(TAC_LABEL, mk_label(func->name), NULL, NULL);
	if(func->var_type == VAR_CHAR)
		tbegin=mk_tac(TAC_BEGINFUNC_CHAR, NULL, NULL, NULL);
	else 
		tbegin=mk_tac(TAC_BEGINFUNC_INT, NULL, NULL, NULL);
	tend=mk_tac(TAC_ENDFUNC,   NULL, NULL, NULL);

	tbegin->prev=tlab;
	code=join_tac(args, code);
	tend->prev=join_tac(tbegin, code);

	return tend;
}

SYM *mk_tmp(void)
{
	SYM *sym;
	char *name;

	name=malloc(12);
	sprintf(name, "t%d", next_tmp++); /* Set up text */
	return mk_var(name);
}

TAC *declare_para(char *name)
{
	return mk_tac(TAC_FORMAL,mk_var(name),NULL,NULL);
}

SYM *declare_func(char *name, int return_value)
{
	SYM *sym=NULL;

	// 先找找有没有这个函数
	sym=lookup_sym(sym_tab_global,name);

	/* name used before declared */
	if(sym!=NULL)
	{
		if(sym->type==SYM_FUNC)
		{
			error("func already declared");
			return NULL;
		}

		if(sym->type !=SYM_UNDEF)
		{
			error("func name already used");
			return NULL;
		}

		return sym;
	}
	
	sym=mk_sym();
	sym->type=SYM_FUNC;
	sym->name=name;
	if(return_value != -1)
		sym->var_type = return_value;
	// 暂时没有地址，等三地址码生成后再填充
	sym->address=NULL;

	insert_sym(&sym_tab_global,sym);
	return sym;
}

TAC *do_assign(SYM *var, EXP *exp)
{
	TAC *code;

	if(var->type !=SYM_VAR) error("assignment to non-variable");

	code=mk_tac(TAC_COPY, var, exp->ret, NULL);
	SYM * temp = exp->ret;
	// printf("temp->type=%d, temp->name=%s, temp->char_value=%c\n",temp->type, temp->name,temp->value);
	// printf("var->type=%d, var->name=%s, var->char_value=%c\n",var->type, var->name, var->value);
	code->prev=exp->tac;

	return code;
}

TAC *do_input(SYM *var)
{
	TAC *code;

	if(var->type !=SYM_VAR) error("input to non-variable");

	code=mk_tac(TAC_INPUT, var, NULL, NULL);

	return code;
}

TAC *do_output(SYM *s)
{
	TAC *code;

	code=mk_tac(TAC_OUTPUT, s, NULL, NULL);

	return code;
}

EXP *do_bin( int binop, EXP *exp1, EXP *exp2)
{
	TAC *temp; /* TAC code for temp symbol */
	TAC *ret; /* TAC code for result */

	/*
	if((exp1->ret->type==SYM_INT) && (exp2->ret->type==SYM_INT))
	{
		int newval;

		switch(binop)
		{
			case TAC_ADD:
			newval=exp1->ret->value + exp2->ret->value;
			break;

			case TAC_SUB:
			newval=exp1->ret->value - exp2->ret->value;
			break;

			case TAC_MUL:
			newval=exp1->ret->value * exp2->ret->value;
			break;

			case TAC_DIV:
			newval=exp1->ret->value / exp2->ret->value;
			break;
		}

		exp1->ret=mk_const(newval);

		return exp1;
	}
	*/
	if(exp1->ret->is_ptr && exp1->ret->arr_size <= 0 && (binop == TAC_ADD || binop == TAC_SUB)){
		int scale = elem_size_bytes(exp1->ret);

		SYM *scaled = mk_tmp();

		TAC *scale_var = mk_tac(TAC_VAR, scaled, NULL, NULL);
		TAC *scale_tac = mk_tac(TAC_MUL, scaled, exp2->ret, mk_const(scale));
		scale_tac->prev = scale_var;

		exp2->ret = scaled;
		exp2->tac = join_tac(exp2->tac, scale_tac);
	}
	temp=mk_tac(TAC_VAR, mk_tmp(), NULL, NULL);
	temp->prev=join_tac(exp1->tac, exp2->tac);
	ret=mk_tac(binop, temp->a, exp1->ret, exp2->ret);
	ret->prev=temp;

	// temp->a->is_ptr = exp1->ret->is_ptr;
	// temp->a->var_type = exp1->ret->var_type;
	// temp->a->type = exp1->ret->type;

	exp1->ret=temp->a;
	exp1->tac=ret;

	return exp1;
}   

EXP *do_cmp( int binop, EXP *exp1, EXP *exp2)
{
	TAC *temp; /* TAC code for temp symbol */
	TAC *ret; /* TAC code for result */

	temp=mk_tac(TAC_VAR, mk_tmp(), NULL, NULL);
	temp->prev=join_tac(exp1->tac, exp2->tac);
	ret=mk_tac(binop, temp->a, exp1->ret, exp2->ret);
	ret->prev=temp;

	temp->a->is_ptr = exp1->ret->is_ptr;
	temp->a->var_type = exp1->ret->var_type;
	temp->a->type = exp1->ret->type;

	exp1->ret=temp->a;
	exp1->tac=ret;

	return exp1;  
}   

EXP *do_un( int unop, EXP *exp) 
{
	TAC *temp; /* TAC code for temp symbol */
	TAC *ret; /* TAC code for result */

	// 建立一个临时变量
	temp=mk_tac(TAC_VAR, mk_tmp(), NULL, NULL);
	// 先计算表达式exp的三地址码，并将其链接在temp之前
	temp->prev=exp->tac;
	// 根据unop的类型，计算表达式的值
	ret=mk_tac(unop, temp->a, exp->ret, NULL);
	// 将temp链接在ret之前，总体逻辑是先计算exp，再建立临时变量，再将exp结果赋值给临时变量
	ret->prev=temp;

	// 更新exp，将temp->a中的值作为exp的结果，将链接起来的总体代码段放在exp->tac里面。
	exp->ret=temp->a;
	exp->tac=ret;

	return exp;
}

EXP *do_addr(int addrop, EXP *exp){
	TAC *temp;
	TAC *ret;

	temp = mk_tac(TAC_VAR, mk_tmp(), NULL, NULL);
	temp->prev = exp->tac;
	ret = mk_tac(addrop, temp->a, exp->ret, NULL);
	ret->prev = temp;


	exp->ret = temp->a;
	exp->tac = ret;

	return exp;
}

EXP *do_deref(int derefop, EXP *exp){
	TAC *temp;
	TAC *ret;
	SYM *ptr = exp->ret;

	temp = mk_tac(TAC_VAR, mk_tmp(), NULL, NULL);
	// 将数据类型进行传递
	if(ptr){
		temp->a->var_type = ptr->var_type;
		temp->a->is_ptr = 0;
		if (ptr->var_type == VAR_STRUCT && ptr->struct_type)
            temp->a->struct_type = ptr->struct_type;
	}

	temp->prev = exp->tac;
	ret = mk_tac(derefop, temp->a, ptr, NULL);
	ret->prev = temp;

	exp->ret = temp->a;
	exp->tac = ret;

	return exp;
}


EXP *arr2ptr1(SYM *var, EXP *index_exp){
	TAC *ret_tac = NULL; // 存储最后整个三地址码块
	
	INT_LIST *dim_list = var->dim_list;
	SYM *index_var = mk_tmp();
	index_var->is_ptr = 1;
	TAC *index_tac = mk_tac(TAC_VAR, index_var, NULL, NULL);
	TAC *tmp_init = do_assign(index_var, mk_exp(NULL, mk_const(0), NULL));
	tmp_init->prev = index_tac;
	int base=1;
	while(dim_list != NULL){
		SYM *index_sym = index_exp->ret;
		TAC *tmp_var = mk_tac(TAC_VAR, mk_tmp(), NULL, NULL);
		TAC *tmp_tac1 = mk_tac(TAC_MUL, tmp_var->a, index_sym, mk_const(base));
		TAC *tmp_tac2 = mk_tac(TAC_ADD, index_var, index_var, tmp_var->a);
		tmp_tac1->prev = tmp_var;
		tmp_tac2->prev = tmp_tac1;
		ret_tac = join_tac(ret_tac, tmp_tac2);
		base *= dim_list->val;
		dim_list = dim_list->next;
		index_exp = index_exp -> next;
	}
	ret_tac = join_tac(tmp_init, ret_tac);
	/* index_var currently holds the linear index (in element count).
	   We must scale it by element size (in bytes) before adding to base address. */
	int esize = elem_size_bytes(var);
	EXP *res;
	EXP *base_addr = do_addr(TAC_ADDR, mk_exp(NULL, var, NULL));
	if(esize != 1) {
		/* create a tmp to hold scaled index */
		SYM *scaled = mk_tmp();
		TAC *t_scaled_var = mk_tac(TAC_VAR, scaled, NULL, NULL);
		TAC *t_scale = mk_tac(TAC_MUL, scaled, index_var, mk_const(esize));
		t_scaled_var->prev = ret_tac;
		t_scale->prev = t_scaled_var;
		EXP *exp_scaled = mk_exp(NULL, scaled, t_scale);
		
		res = do_bin(TAC_ADD, base_addr, exp_scaled);
	} else {
		EXP *exp = mk_exp(NULL, index_var, ret_tac);
		res = do_bin(TAC_ADD, base_addr, exp);
	}

	/* mark the result as an address (pointer) and propagate type information */
	if(res && res->ret){
		res->ret->is_ptr = 1;
		res->ret->var_type = var->var_type;
		if(var->var_type == VAR_STRUCT && var->struct_type) res->ret->struct_type = var->struct_type;
	}
	return res;
}

TAC *do_call(char *name, EXP *arglist)
{
	EXP  *alt; /* For counting args */
	TAC *code; /* Resulting code */
	TAC *temp; /* Temporary for building code */

	code=NULL;
	for(alt=arglist; alt !=NULL; alt=alt->next) code=join_tac(code, alt->tac);

	while(arglist !=NULL) /* Generate ARG instructions */
	{
		temp=mk_tac(TAC_ACTUAL, arglist->ret, NULL, NULL);
		temp->prev=code;
		code=temp;

		alt=arglist->next;
		arglist=alt;
	};

	temp=mk_tac(TAC_CALL, NULL, (SYM *)strdup(name), NULL);
	temp->prev=code;
	code=temp;

	return code;
}

EXP *do_call_ret(char *name, EXP *arglist)
{
	EXP  *alt; /* For counting args */
	SYM *ret; /* Where function result will go */
	TAC *code; /* Resulting code */
	TAC *temp; /* Temporary for building code */

	ret=mk_tmp(); /* For the result */
	// SYM *func_sym = lookup_sym(sym_tab_global,name);
	// 设置返回值的变量类型
	// ret->var_type = func_sym->var_type;
	code=mk_tac(TAC_VAR, ret, NULL, NULL);

	for(alt=arglist; alt !=NULL; alt=alt->next) code=join_tac(code, alt->tac);

	while(arglist !=NULL) /* Generate ARG instructions */
	{
		temp=mk_tac(TAC_ACTUAL, arglist->ret, NULL, NULL);
		temp->prev=code;
		code=temp;

		alt=arglist->next;
		arglist=alt;
	};

	temp=mk_tac(TAC_CALL, ret, (SYM *)strdup(name), NULL);
	temp->prev=code;
	code=temp;

	return mk_exp(NULL, ret, code);
}

// 生成标签字符串，返回"L"+数字形式的标签
char *mk_lstr(int i)
{
	char lstr[10]="L";
	sprintf(lstr,"L%d",i);
	return(strdup(lstr));	
}

// 生成if语句的三地址码
TAC *do_if(EXP *exp, TAC *stmt)
{
	// 生成标签的三地址码
	TAC *label=mk_tac(TAC_LABEL, mk_label(mk_lstr(next_label++)), NULL, NULL);
	// 如果 exp->ret 的值是0的话，跳转到 label 标签处执行
	TAC *code=mk_tac(TAC_IFZ, label->a, exp->ret, NULL);

	// 先计算出if条件表达式所需要的三地址码，然后连接上stmt语句的三地址码，最后连接上标签的三地址码
	// 如果条件为假，则跳转到标签处执行
	code->prev=exp->tac;
	code=join_tac(code, stmt);
	label->prev=code;

	return label;
}

// 生成if-else语句的三地址码
TAC *do_test(EXP *exp, TAC *stmt1, TAC *stmt2)
{
	TAC *label1=mk_tac(TAC_LABEL, mk_label(mk_lstr(next_label++)), NULL, NULL);
	TAC *label2=mk_tac(TAC_LABEL, mk_label(mk_lstr(next_label++)), NULL, NULL);
	TAC *code1=mk_tac(TAC_IFZ, label1->a, exp->ret, NULL);
	TAC *code2=mk_tac(TAC_GOTO, label2->a, NULL, NULL);

	code1->prev=exp->tac; /* Join the code */
	code1=join_tac(code1, stmt1);
	code2->prev=code1;
	label1->prev=code2;
	label1=join_tac(label1, stmt2);
	label2->prev=label1;
	
	return label2;
}

// 把相关标签压入标签栈
void push_label(LABEL **stack, int lab){
	LABEL *new_label=(LABEL *)malloc(sizeof(LABEL));
	new_label->lable=lab;
	new_label->next=*stack;
	*stack=new_label;
}

// 把相关标签弹出标签栈
void pop_label(LABEL **stack){
	if(*stack == NULL){
		printf("pop_error:empty label stack!\n");
		return;
	}
	LABEL *tmp=(*stack)->next;
	free(*stack);
	*stack=tmp;
}

// 返回栈顶元素
int top_label(LABEL **stack){
	if(*stack == NULL){
		printf("top_error: empty label stack!\n");
		return -1;
	}
	return (*stack)->lable;
}

// 生成while语句的三地址码
TAC *do_while(EXP *exp, TAC *stmt) 
{
	//TAC *label=mk_tac(TAC_LABEL, mk_label(mk_lstr(next_label++)), NULL, NULL);
	// 循环结束的标签在break_stack中，循环开始的标签在continue_stack中
	int begin_num=top_label(&continue_stack);
	int end_num=top_label(&break_stack);

	if(begin_num < 0 || end_num < 0){
		error("while label error!\n");
		return NULL;
	}

	TAC* begin_label=mk_tac(TAC_LABEL, mk_label(mk_lstr(begin_num)), NULL, NULL);
	TAC *code1=mk_tac(TAC_GOTO, begin_label->a, NULL, NULL);

	code1->prev=stmt; /* Bolt on the goto */

	// TAC *temp_tac=join_tac(label, do_if(exp, code));
	TAC *end_label=mk_tac(TAC_LABEL, mk_label(mk_lstr(end_num)), NULL, NULL);
	TAC *code2=mk_tac(TAC_IFZ, end_label->a, exp->ret, NULL);

	code2->prev=exp->tac;
	code2=join_tac(code2, code1);
	end_label->prev=code2;
	

	// 按照规律来说，break跳转到while之后，所以跳转到while标签+1;

	return join_tac(begin_label, end_label);
}

TAC *do_for(TAC *init, EXP *test, TAC *step, TAC *stmt){
	// for循环的continue跳转到step处，所以提前扎进去的标签是step的标签。
	int step_num=top_label(&continue_stack);
	int end_num=top_label(&break_stack);

	if(step < 0 || end_num < 0){
		error("for label error!\n");
		return NULL;
	}

	TAC *begin_label=mk_tac(TAC_LABEL, mk_label(mk_lstr(next_label++)), NULL, NULL);
	TAC *step_label=mk_tac(TAC_LABEL, mk_label(mk_lstr(step_num)), NULL, NULL);
	TAC *code1=mk_tac(TAC_GOTO, begin_label->a, NULL, NULL);

	begin_label->prev = init;
	code1->prev = step;
	code1 = join_tac(step_label, code1);
	code1 = join_tac(stmt, code1);

	// TAC *temp_tac=join_tac(label, do_if(test, code));
	TAC *end_label=mk_tac(TAC_LABEL, mk_label(mk_lstr(end_num)), NULL, NULL);
	TAC *code2=mk_tac(TAC_IFZ, end_label->a, test->ret, NULL);

	code2->prev=test->tac;
	code2=join_tac(code2, code1);
	end_label->prev=code2;

	return join_tac(begin_label, end_label);
}

TAC *do_switch(EXP *exp, TAC *stmt){
	TAC *switch_code = exp->tac;
	TAC *case_code = stmt;

	int end_label = top_label(&break_stack);
	
	TAC *cur=NULL; 		/* Current TAC */
	// prev记录当前最后的一个TAC
	TAC *prev=case_code; 	/* Previous TAC */

	while(prev != NULL)
	{
		prev->next=cur;
		cur=prev;
		prev=prev->prev;
	}
	
	for(TAC *cur_case = cur; cur_case != NULL; cur_case = cur_case->next){
		
		if(cur_case->op == TAC_CASE){
			// printf("CASE!!!!!!!!!!\n");
			TAC *tmp_case = do_if(do_cmp(TAC_EQ, mk_exp(NULL, exp->ret, NULL), mk_exp(NULL, cur_case->a, NULL)), cur_case->case_body);
			// 这句话有问题！！！！！！-
			switch_code = join_tac(switch_code, tmp_case);
			
		}
		else if(cur_case->op == TAC_DEFAULT){
			// printf("DEFAULT!!!!!!!!!!\n");
			switch_code = join_tac(switch_code, cur_case->case_body);
		}
	}

	TAC *label = mk_tac(TAC_LABEL, mk_label(mk_lstr(end_label)), NULL, NULL);
	switch_code = join_tac(switch_code, label);


	return switch_code;
}

// 
TAC *do_break(){
	int lab = top_label(&break_stack);
	if(lab < 0) {
		error("break used outside of loop\n");
		return NULL;
	}

	/* create a goto to the loop-exit label */
	TAC *t = mk_tac(TAC_GOTO, mk_label(mk_lstr(lab)), NULL, NULL);
	return t;
}

//
TAC *do_continue(){
	int lab = top_label(&continue_stack);
	if(lab < 0){
		error("continue used outside of loop\n");
		return NULL;
	}

	TAC *t = mk_tac(TAC_GOTO, mk_label(mk_lstr(lab)), NULL, NULL);
	return t;
}

TAC *do_store(EXP *addr, EXP *value){
	TAC *t = mk_tac(TAC_STORE, addr->ret, value->ret, NULL);
	t->prev = join_tac(addr->tac, value->tac);
	return t;
}

SYM *get_var(char *name)
{
	SYM *sym=NULL; /* Pointer to looked up symbol */

	if(scope) sym=lookup_sym(sym_tab_local,name);

	if(sym==NULL) sym=lookup_sym(sym_tab_global,name);

	if(sym==NULL)
	{
		error("name not declared as local/global variable");
		return NULL;
	}

	if(sym->type!=SYM_VAR && sym->type!=SYM_STRUCT)
	{
		error("not a variable or struct!");
		return NULL;
	}

	return sym;
} 

EXP *mk_exp(EXP *next, SYM *ret, TAC *code)
{
	EXP *exp=(EXP *)malloc(sizeof(EXP));

	exp->next=next;
	exp->ret=ret;
	exp->tac=code;

	return exp;
}

SYM *mk_text(char *text)
{
	SYM *sym=NULL; /* Pointer to looked up symbol */

	sym=lookup_sym(sym_tab_global,text);

	/* text already used */
	if(sym!=NULL)
	{
		return sym;
	}

	/* text unseen before */
	sym=mk_sym();
	sym->type=SYM_TEXT;
	sym->name=text;
	sym->label=next_label++;

	insert_sym(&sym_tab_global,sym);
	return sym;
}

SYM *mk_const(int n)
{
	SYM *sym=NULL;

	char name[10];
	sprintf(name, "%d", n);

	sym=lookup_sym(sym_tab_global, name);
	if(sym!=NULL)
	{
		return sym;
	}

	sym=mk_sym();
	sym->type=SYM_INT;
	sym->value=n;
	sym->name=strdup(name);
	insert_sym(&sym_tab_global,sym);

	return sym;
}     

INT_LIST *link_dim(INT_LIST *head, int dim_size){
	INT_LIST *new_dim = (INT_LIST *)malloc(sizeof(INT_LIST));
	new_dim->val = dim_size;
	if(head == NULL){
		new_dim->next = NULL;
		return new_dim;
	}
	else{
		new_dim->next = head;
		return new_dim;
	}
}

EXP*link_exp_dim(EXP *head, EXP *new_exp){
	EXP *new_dim = (EXP *)malloc(sizeof(EXP));
	*new_dim = *new_exp;
	// print_sym(new_exp->ret);
	if(head == NULL){
		new_dim->next =NULL;
		return new_dim;
	}
	else{
		new_dim->next = head;
		return new_dim;
	}
}

void set_arr(SYM *var, INT_LIST *dim_list){
	var->dim_list = NULL;
	while(dim_list != NULL){
		INT_LIST *new = (INT_LIST *)malloc(sizeof(INT_LIST));
		new->val = dim_list->val;
		new->next = var->dim_list;
		var->dim_list = new;
		dim_list = dim_list->next;
	}
	INT_LIST *t = var -> dim_list;
	int sum=1;
	while(t != NULL){
		var->dim_count++;
		sum = sum * t->val;
		t = t->next;
	}
	var->arr_size = sum;
}

SYM *mk_field_sym(char *name, int var_type){
	SYM *f = mk_sym();
	f->type = SYM_VAR;
	f->name = strdup(name);
	f->var_type = var_type;
	f->offset = -1;
	f->next = NULL;
	f->struct_next = NULL;
	f->arr_size = 0;
	f->dim_count = 0;
	f->dim_list = NULL;
	f->struct_fields = NULL;
	f->struct_type = NULL;
	f->is_ptr = 0;
	return f;
}

SYM *mk_field_ptr_sym(char *name, int var_type){
	SYM *f = mk_sym();
	f->type = SYM_VAR;
	f->name = strdup(name);
	f->var_type = var_type;
	f->offset = -1;
	f->next = NULL;
	f->struct_next = NULL;
	f->arr_size = 0;
	f->dim_count = 0;
	f->dim_list = NULL;
	f->struct_fields = NULL;
	f->struct_type = NULL;
	f->is_ptr = 1;
	return f;
}

SYM *mk_field_array_sym(char *name, int var_type, int size){
	SYM *f = mk_sym();
	f->type = SYM_VAR;
	f->name = strdup(name);
	f->var_type = var_type;
	f->offset = -1;
	f->next = NULL;
	f->struct_next = NULL;
	f->arr_size = size;
	f->dim_count = 1;
	INT_LIST *new =(INT_LIST *)malloc(sizeof(INT_LIST));
	new->val =size;
	new->next = NULL; 
	f->dim_list = new;
	// f->dim_list = NULL;
	f->struct_fields = NULL;
	f->struct_type = NULL;
	f->is_ptr = 1;
	return f;
}

SYM *mk_field_struct_sym(char *name, SYM *struct_sym){
	SYM *f = mk_sym();
	f->type = SYM_VAR;
	f->name = strdup(name);
	f->var_type = VAR_STRUCT;
	f->offset = -1;
	f->next = NULL;
	f->struct_next = NULL;
	f->arr_size = 0;
	f->dim_count = 0;
	f->dim_list = NULL;
	f->struct_fields = NULL;
	f->struct_type = struct_sym;
	f->is_ptr = 0;
	return f;
}

SYM *mk_field_struct_array_sym(char *name, SYM *struct_sym, int size){
	SYM *f = mk_sym();
	f->type = SYM_VAR;
	f->name = strdup(name);
	f->var_type = VAR_STRUCT;
	f->offset = -1;
	f->next = NULL;
	f->struct_next = NULL;
	f->arr_size = size;
	f->dim_count = 1;
	INT_LIST *new =(INT_LIST *)malloc(sizeof(INT_LIST));
	new->val =size;
	new->next = NULL; 
	f->dim_list = new;
	f->struct_fields = NULL;
	f->struct_type = struct_sym;
	f->is_ptr = 1;
	return f;
}

SYM *join_field_list(SYM *field_list , SYM *field){
	SYM *head = field_list;
	while(field_list->struct_next != NULL){
		field_list = field_list->struct_next;
	}
	field_list->struct_next = field;
	return head;
}

TAC *declare_struct(char *name, SYM *field_list_head){
	SYM *s = mk_sym();
    s->type = SYM_STRUCT;
    s->name = strdup(name);
    s->struct_fields = field_list_head;

    // 计算offsets

	s->value = struct_size_bytes(s);;
    // attach s into global sym table
    insert_sym(&sym_tab_global, s);

	// 返回创建的结构体，这个创建应当和TAC_VAR的效果一致
	TAC *cur = mk_tac(TAC_STRUCT,s,NULL,NULL);
	return cur;
}


SYM *find_field(SYM *struct_sym, char *fieldname) {
    for(SYM *f = struct_sym->struct_fields; f != NULL; f = f->struct_next) {
        if(strcmp(f->name, fieldname) == 0) return f;
    }
    return NULL;
}

EXP *do_fieldaddr(EXP *base, SYM *field) {
    SYM *tmp_addr;
    TAC *tvar = mk_tac(TAC_VAR, mk_tmp(), NULL, NULL);
    tmp_addr = tvar->a; // tmp
    
    EXP *base_addr_exp = NULL;
    if(base->ret->type == SYM_VAR && base->ret->is_ptr == 0) {
        base_addr_exp = do_addr(TAC_ADDR, base); 
    } else {
        
        base_addr_exp = base;
    }
	
	TAC *tadd = mk_tac(TAC_ADD, tmp_addr, base_addr_exp->ret, mk_const(field->offset));
    base_addr_exp->tac = join_tac(tvar, base_addr_exp->tac);
	tadd->prev = base_addr_exp->tac;
    return mk_exp(NULL, tmp_addr, tadd);
}

EXP *do_field_access(EXP *base, char *fieldname) {
	// 要复制字段信息
    SYM *struct_sym = base->ret->struct_type;
    SYM *field = find_field(struct_sym, fieldname);
    EXP *addr = do_fieldaddr(base, field);

    SYM *tmp_val = mk_tmp();

	tmp_val->var_type = field->var_type;
	tmp_val->is_ptr = field->is_ptr;
	if (field->var_type == VAR_STRUCT && field->struct_type)
        tmp_val->struct_type = field->struct_type;

	if(field->var_type == VAR_STRUCT){
		return addr;
	}
	else{
		TAC *tvar = mk_tac(TAC_VAR, tmp_val, NULL, NULL);
    	TAC *tload = mk_tac(TAC_LOAD, tmp_val, addr->ret, NULL);
    	tload->prev = join_tac(addr->tac, tvar);
		tmp_val->origin_addr_exp = addr;
    	return mk_exp(NULL, tmp_val, tload);
	}
}


TAC *do_field_store(EXP *base, char *fieldname, EXP *value) {
    SYM *struct_sym = base->ret->struct_type;
    SYM *field = find_field(struct_sym, fieldname);
    EXP *addr = do_fieldaddr(base, field);
    TAC *tstore = mk_tac(TAC_STORE, addr->ret, value->ret, NULL);
    tstore->prev = join_tac(addr->tac, value->tac);
    return tstore;
}

EXP *do_field_array_access(EXP *base, char *fieldname, EXP *index_exp) {
    SYM *struct_sym = base->ret->struct_type;
    SYM *field = find_field(struct_sym, fieldname);

    /* 1. 先算出该字段在 struct 内的起始地址，相当于 & (base->field[0]) */
    EXP *addr0 = do_fieldaddr(base, field);   // 返回一个地址表达式

    /* 2. 仿照 arr2ptr1，根据 field->dim_list 和 index_exp 计算线性下标，
          再乘以 elem_size_bytes(field)，加到 addr0 上，得到元素地址。*/

    INT_LIST *dim_list = field->dim_list;
    SYM *index_var = mk_tmp();
    TAC *index_tac = mk_tac(TAC_VAR, index_var, NULL, NULL);
    TAC *tmp_init = do_assign(index_var, mk_exp(NULL, mk_const(0), NULL));
    tmp_init->prev = index_tac;
    TAC *ret_tac = NULL;
    int base_size = 1;
    EXP *idx = index_exp;

    while (dim_list != NULL && idx != NULL) {
        SYM *index_sym = idx->ret;
        TAC *tmp_var = mk_tac(TAC_VAR, mk_tmp(), NULL, NULL);
        TAC *tmp_mul = mk_tac(TAC_MUL, tmp_var->a, index_sym, mk_const(base_size));
        TAC *tmp_add = mk_tac(TAC_ADD, index_var, index_var, tmp_var->a);
        tmp_mul->prev = tmp_var;
        tmp_add->prev = tmp_mul;
        ret_tac = join_tac(ret_tac, tmp_add);

        base_size *= dim_list->val;
        dim_list = dim_list->next;
        idx = idx->next;
    }
    ret_tac = join_tac(tmp_init, ret_tac);

    int esize = elem_size_bytes(field);
    EXP *addr_final = NULL;
    if (esize != 1) {
        SYM *scaled = mk_tmp();
        TAC *t_scaled_var = mk_tac(TAC_VAR, scaled, NULL, NULL);
        TAC *t_scale = mk_tac(TAC_MUL, scaled, index_var, mk_const(esize));
        t_scaled_var->prev = ret_tac;
        t_scale->prev = t_scaled_var;
        EXP *exp_scaled = mk_exp(NULL, scaled, t_scale);
        /* 关键：以 addr0 为基址做加法，而不是 var 本身 */
        addr_final = do_bin(TAC_ADD, addr0, exp_scaled);
    } else {
        EXP *exp_idx = mk_exp(NULL, index_var, ret_tac);
        addr_final = do_bin(TAC_ADD, addr0, exp_idx);
    }

    /* 标记地址表达式的类型：指向 field 的元素 */
    if (addr_final && addr_final->ret) {
        addr_final->ret->is_ptr = 1;
        addr_final->ret->var_type = field->var_type;
        if (field->var_type == VAR_STRUCT && field->struct_type)
            addr_final->ret->struct_type = field->struct_type;
    }

	if(field->var_type == VAR_STRUCT)
		return addr_final;
	else
    	return do_deref(TAC_LOAD, addr_final);
}

EXP *do_struct_list_arr(EXP *list, char *fieldname, EXP *index_exp){
	// 暂时不会出现 list == NULL 的情况，所以暂时不考虑
	SYM *struct_sym = list->ret->struct_type;
    SYM *field = find_field(struct_sym, fieldname);

    /* 1. 先算出该字段在 struct 内的起始地址，相当于 & (base->field[0]) */
    EXP *addr0 = do_fieldaddr(list, field);   // 返回一个地址表达式

    /* 2. 仿照 arr2ptr1，根据 field->dim_list 和 index_exp 计算线性下标，
          再乘以 elem_size_bytes(field)，加到 addr0 上，得到元素地址。*/

    INT_LIST *dim_list = field->dim_list;
    SYM *index_var = mk_tmp();
    TAC *index_tac = mk_tac(TAC_VAR, index_var, NULL, NULL);
    TAC *tmp_init = do_assign(index_var, mk_exp(NULL, mk_const(0), NULL));
    tmp_init->prev = index_tac;
    TAC *ret_tac = NULL;
    int base_size = 1;
    EXP *idx = index_exp;

    while (dim_list != NULL && idx != NULL) {
        SYM *index_sym = idx->ret;
        TAC *tmp_var = mk_tac(TAC_VAR, mk_tmp(), NULL, NULL);
        TAC *tmp_mul = mk_tac(TAC_MUL, tmp_var->a, index_sym, mk_const(base_size));
        TAC *tmp_add = mk_tac(TAC_ADD, index_var, index_var, tmp_var->a);
        tmp_mul->prev = tmp_var;
        tmp_add->prev = tmp_mul;
        ret_tac = join_tac(ret_tac, tmp_add);

        base_size *= dim_list->val;
        dim_list = dim_list->next;
        idx = idx->next;
    }
    ret_tac = join_tac(tmp_init, ret_tac);

    int esize = elem_size_bytes(field);
    EXP *addr_final;
    if (esize != 1) {
        SYM *scaled = mk_tmp();
        TAC *t_scaled_var = mk_tac(TAC_VAR, scaled, NULL, NULL);
        TAC *t_scale = mk_tac(TAC_MUL, scaled, index_var, mk_const(esize));
        t_scaled_var->prev = ret_tac;
        t_scale->prev = t_scaled_var;
        EXP *exp_scaled = mk_exp(NULL, scaled, t_scale);
        /* 关键：以 addr0 为基址做加法，而不是 var 本身 */
        addr_final = do_bin(TAC_ADD, addr0, exp_scaled);
    } else {
        EXP *exp_idx = mk_exp(NULL, index_var, ret_tac);
        addr_final = do_bin(TAC_ADD, addr0, exp_idx);
    }

    /* 标记地址表达式的类型：指向 field 的元素 */
    if (addr_final && addr_final->ret) {
        addr_final->ret->is_ptr = 1;
        addr_final->ret->var_type = field->var_type;
        if (field->var_type == VAR_STRUCT && field->struct_type)
            addr_final->ret->struct_type = field->struct_type;
    }

    /* 3. 像普通数组一样 LOAD 出元素值（注意会走我们刚改过的 do_deref，
          struct 类型信息会继续往后传，保证再 .d 没问题） */
    return addr_final;
}


TAC *do_field_array_store(EXP *base, char *fieldname, EXP *index_exp, EXP *value) {
    /* 前半段基本和 do_field_array_access 一样，算出 addr_final->ret 作为目的地址 */

    SYM *struct_sym = base->ret->struct_type;
    SYM *field = find_field(struct_sym, fieldname);

    /* 1. 先算出该字段在 struct 内的起始地址，相当于 & (base->field[0]) */
    EXP *addr0 = do_fieldaddr(base, field);   // 返回一个地址表达式

    /* 2. 仿照 arr2ptr1，根据 field->dim_list 和 index_exp 计算线性下标，
          再乘以 elem_size_bytes(field)，加到 addr0 上，得到元素地址。*/

    INT_LIST *dim_list = field->dim_list;
    SYM *index_var = mk_tmp();
    TAC *index_tac = mk_tac(TAC_VAR, index_var, NULL, NULL);
    TAC *tmp_init = do_assign(index_var, mk_exp(NULL, mk_const(0), NULL));
    tmp_init->prev = index_tac;
    TAC *ret_tac = NULL;
    int base_size = 1;
    EXP *idx = index_exp;

    while (dim_list != NULL && idx != NULL) {
        SYM *index_sym = idx->ret;
        TAC *tmp_var  = mk_tac(TAC_VAR, mk_tmp(), NULL, NULL);
        TAC *tmp_mul  = mk_tac(TAC_MUL, tmp_var->a, index_sym, mk_const(base_size));
        TAC *tmp_add  = mk_tac(TAC_ADD, index_var, index_var, tmp_var->a);
        tmp_mul->prev = tmp_var;
        tmp_add->prev = tmp_mul;
        ret_tac = join_tac(ret_tac, tmp_add);

        base_size  *= dim_list->val;
        dim_list    = dim_list->next;
        idx         = idx->next;
    }
    ret_tac = join_tac(tmp_init, ret_tac);

    int esize = elem_size_bytes(field);
    EXP *addr_final;
    if (esize != 1) {
        SYM *scaled = mk_tmp();
        TAC *t_scaled_var = mk_tac(TAC_VAR, scaled, NULL, NULL);
        TAC *t_scale      = mk_tac(TAC_MUL, scaled, index_var, mk_const(esize));
        t_scaled_var->prev = ret_tac;
        t_scale->prev      = t_scaled_var;
        EXP *exp_scaled    = mk_exp(NULL, scaled, t_scale);
        /* 关键：以 addr0 为基址做加法，而不是 var 本身 */
        addr_final = do_bin(TAC_ADD, addr0, exp_scaled);
    } else {
        EXP *exp_idx = mk_exp(NULL, index_var, ret_tac);
        addr_final   = do_bin(TAC_ADD, addr0, exp_idx);
    }

    /* 标记地址表达式的类型：指向 field 的元素 */
    if (addr_final && addr_final->ret) {
        addr_final->ret->is_ptr    = 1;
        addr_final->ret->var_type  = field->var_type;
        if (field->var_type == VAR_STRUCT && field->struct_type)
            addr_final->ret->struct_type = field->struct_type;
    }

    TAC *tstore = mk_tac(TAC_STORE, addr_final->ret, value->ret, NULL);
    tstore->prev = join_tac(addr_final->tac, value->tac);
    return tstore;
}

char *to_str(SYM *s, char *str) 
{
	if(s==NULL)	return "NULL";

	switch(s->type)
	{
		case SYM_FUNC:
		case SYM_VAR:
		/* Just return the name */
		return s->name;

		case SYM_STRUCT:
		return s->name;

		case SYM_TEXT:
		/* Put the address of the text */
		sprintf(str, "L%d", s->label);
		return str;

		case SYM_INT:
		/* Convert the number to string */
		sprintf(str, "%d", s->value);
		return str;

		case SYM_CHAR:
		/* Convert the char to string */
		sprintf(str, "%c", s->value);
		return str;

		default:
		/* Unknown arg type */
		printf("%d\n", s->offset);
		error("unknown TAC arg type");
		return "?";
	}
} 

void out_str(FILE *f, const char *format, ...) {
    va_list args;
    va_start(args, format);
    vfprintf(f, format, args);
    va_end(args);
}

void out_sym(FILE *f, SYM *s)
{
	out_str(f, "%p\t%s", s, s->name);
}

void out_tac(FILE *f, TAC *i)
{
	char sa[12]; /* For text of TAC args */
	char sb[12];
	char sc[12];

	switch(i->op)
	{
		case TAC_UNDEF:
		fprintf(f, "undef");
		break;

		case TAC_ADD:
		fprintf(f, "%s = %s + %s", to_str(i->a, sa), to_str(i->b, sb), to_str(i->c, sc));
		break;

		case TAC_SUB:
		fprintf(f, "%s = %s - %s", to_str(i->a, sa), to_str(i->b, sb), to_str(i->c, sc));
		break;

		case TAC_MUL:
		fprintf(f, "%s = %s * %s", to_str(i->a, sa), to_str(i->b, sb), to_str(i->c, sc));
		break;

		case TAC_DIV:
		fprintf(f, "%s = %s / %s", to_str(i->a, sa), to_str(i->b, sb), to_str(i->c, sc));
		break;

		case TAC_EQ:
		fprintf(f, "%s = (%s == %s)", to_str(i->a, sa), to_str(i->b, sb), to_str(i->c, sc));
		break;

		case TAC_NE:
		fprintf(f, "%s = (%s != %s)", to_str(i->a, sa), to_str(i->b, sb), to_str(i->c, sc));
		break;

		case TAC_LT:
		fprintf(f, "%s = (%s < %s)", to_str(i->a, sa), to_str(i->b, sb), to_str(i->c, sc));
		break;

		case TAC_LE:
		fprintf(f, "%s = (%s <= %s)", to_str(i->a, sa), to_str(i->b, sb), to_str(i->c, sc));
		break;

		case TAC_GT:
		fprintf(f, "%s = (%s > %s)", to_str(i->a, sa), to_str(i->b, sb), to_str(i->c, sc));
		break;

		case TAC_GE:
		fprintf(f, "%s = (%s >= %s)", to_str(i->a, sa), to_str(i->b, sb), to_str(i->c, sc));
		break;

		case TAC_NEG:
		fprintf(f, "%s = - %s", to_str(i->a, sa), to_str(i->b, sb));
		break;

		case TAC_ADDR:
		fprintf(f, "%s = & %s", to_str(i->a, sa), to_str(i->b, sb));
		break;

		case TAC_LOAD:
		fprintf(f, "%s = * %s", to_str(i->a, sa), to_str(i->b, sb));
		break;

		case TAC_STORE:
		fprintf(f, "* %s = %s", to_str(i->a, sa), to_str(i->b, sb));
		break;

		// case TAC_ARRADDR:
		// fprintf(f, "%s = & %s[%s]", to_str(i->a, sa), to_str(i->b, sb), to_str(i->c, sc));
		// break;

		case TAC_COPY:
		fprintf(f, "%s = %s", to_str(i->a, sa), to_str(i->b, sb));
		break;

		case TAC_GOTO:
		fprintf(f, "goto %s", i->a->name);
		break;

		case TAC_IFZ:
		fprintf(f, "ifz %s goto %s", to_str(i->b, sb), i->a->name);
		break;

		case TAC_ACTUAL:
		fprintf(f, "actual %s", to_str(i->a, sa));
		break;

		case TAC_FORMAL:
		fprintf(f, "formal %s", to_str(i->a, sa));
		break;

		case TAC_CALL:
		if(i->a==NULL) fprintf(f, "call %s", (char *)i->b);
		else fprintf(f, "%s = call %s", to_str(i->a, sa), (char *)i->b);
		break;

		case TAC_INPUT:
		fprintf(f, "input %s", to_str(i->a, sa));
		break;

		case TAC_OUTPUT:
		fprintf(f, "output %s", to_str(i->a, sa));
		break;

		case TAC_RETURN:
		fprintf(f, "return %s", to_str(i->a, sa));
		break;

		case TAC_LABEL:
		fprintf(f, "label %s", i->a->name);
		break;

		case TAC_VAR:
		// print_sym(i->a);
		fprintf(f, "var %s", to_str(i->a, sa));
		break;

		case TAC_STRUCT:
		fprintf(f, "struct %s", to_str(i->a, sa));
		break;

		case TAC_BEGINFUNC_INT:
		fprintf(f, "begin int");
		break;

		case TAC_BEGINFUNC_CHAR:
		fprintf(f, "begin char");
		break;

		case TAC_ENDFUNC:
		fprintf(f, "end");
		break;

		case TAC_NOP:
		fprintf(f, "nop");
		break;

		default:
		error("unknown TAC opcode");
		break;
	}
}

// debug
void print_sym(SYM *s){
	printf(" type:%d\n scope:%d\n name:%s\n var_type:%d\n", s->type, s->scope, s->name, s->var_type);
	printf(" is_ptr:%d\n offset:%d\n value:%d\n arr_size:%d\n",s->is_ptr, s->offset, s->value, s->arr_size);
	printf(" dim_count:%d\n label:%d\n\n", s->dim_count, s->label);
}

void bb_build(){
	// 只找到入口和出口即可，因为可以顺着TAC链表找到中间语句
	// 要记录TAC在哪个bb中
	TAC *cur;
	BB *cur_bb = NULL;
	for(cur = tac_first; cur !=NULL; cur=cur->next){
		if(cur->op == TAC_LABEL || cur_bb == NULL){
			// 新建基本块
			BB *new_bb = (BB *)malloc(sizeof(BB));
			new_bb->num = bb_count++;
			new_bb->tac_entrance = cur;
			new_bb->tac_exit = NULL;
			cur_bb = new_bb;
		}
		//else{
			if(cur_bb && (cur->op == TAC_GOTO || cur->op == TAC_IFZ
				||cur->op == TAC_ENDFUNC || cur->next == NULL || cur->next->op == TAC_LABEL)){
				// 基本块出口
				cur_bb->tac_exit = cur;

				bb_first = bb_first == NULL ? cur_bb : bb_first;
				bb_last = bb_last == NULL ? cur_bb : bb_last;
				bb_last->next = cur_bb;
				bb_last = cur_bb;
				cur_bb->next = NULL;
				cur_bb = NULL;
			}
		//}
		cur -> bb_num = bb_count - 1;
	}
}

void cfg_build(){
	for(int i = 0; i < BBMAX; i++){
		bb_succ[i] = NULL;
	}
	edge_build();
}

void edge_build(){
	for(BB *b = bb_first; b != NULL; b = b->next){
		TAC *exit = b->tac_exit;
		if(exit == NULL){
			printf("exit == NULL\n");
			continue;
		}
			

		switch(exit->op){
			case TAC_GOTO:{
				BB *target = find_bb_by_label(exit->a);
				if(target)
					add_edge(b, target);
				break;}
			case TAC_IFZ:{
				BB *target = find_bb_by_label(exit->a);
				if(target)
					add_edge(b, target);
				if(b->next && !is_func_label(b->next->tac_entrance->a)){
					add_edge(b, b->next);
				}
				break;}
			case TAC_ENDFUNC:
				break;

			default:
				
				if(b->next && !is_func_label(b->next->tac_entrance->a)){
					add_edge(b, b->next);
				}
				break;
		}
	}
}

int is_func_label(SYM *lab){
	if(lab == NULL || lab->name == NULL)
		return 0;
	for(SYM *s = sym_tab_global; s != NULL; s = s->next){
		if(s->type == SYM_FUNC && s->name && strcmp(s->name, lab->name) == 0)
			return 1;
	}
	return 0;
}

BB *find_bb_by_label(SYM *lab){
	if(lab == NULL || lab->name == NULL)
		return NULL;
	for(BB *b = bb_first; b != NULL; b = b->next){
		TAC *t = b->tac_entrance;
		if(t && t->op == TAC_LABEL && t->a && t->a->name && strcmp(t->a->name, lab->name) == 0 )
			return b;
	}
	return NULL;
}

void add_edge(BB *from, BB *to){
	if(!from || !to )
		return;
	// 处理出边
	EDGE *e = (EDGE *)malloc(sizeof(EDGE));
	e->to_bb = to;
	e->next = bb_succ[from->num];
	bb_succ[from->num] = e;
}

// 标记可达基本块，不可达的基本块后面优化删去
void dfs_mark_bb(BB *b, int reachable[]){
	if(b == NULL)
		return;
	if(reachable[b->num])
		return;
	
	reachable[b->num] = 1;

	for(EDGE *e = bb_succ[b->num]; e != NULL; e = e->next){
		dfs_mark_bb(e->to_bb, reachable);
	}
}

void simplify_branch_conditions(){
	for(TAC *t = tac_first; t != NULL; t = t->next){
		if(t->op == TAC_IFZ && t->b && is_constant(t->b)){
			int v = t->b->value;
			if(v == 0){
				t->op = TAC_GOTO;
				t->b = NULL;
				t->c = NULL;
			}
			else{
				t->op = TAC_NOP;
				t->a = t->b = t->c = NULL;
			}
		}
	}
}

void dead_code_elimination(){
    int reachable[BBMAX] = {0};

    /* 第一步：先把“只有声明”的基本块标记为可达
       一般就是全局变量 / 结构体声明所在的基本块 */
    for (BB *b = bb_first; b != NULL; b = b->next) {
        int only_decls = 1;
        TAC *t = b->tac_entrance;

        while (t != NULL) {
            if (t->op != TAC_VAR && t->op != TAC_STRUCT) {
                only_decls = 0;
                break;
            }
            if (t == b->tac_exit)
                break;
            t = t->next;
        }

        if (only_decls) {
            /* 声明块一律保留，不当作死代码 */
            reachable[b->num] = 1;
        }
    }

    /* 第二步：从每个函数入口 label 出发做 DFS 标记可达块 */
    for (BB *b = bb_first; b != NULL; b = b->next) {
        TAC *ent = b->tac_entrance;
        if (ent && ent->op == TAC_LABEL && ent->a && is_func_label(ent->a)) {
            dfs_mark_bb(b, reachable);
        }
    }

    /* 第三步：删掉真正不可达的块（既不是声明块，又从任何函数入口到不了） */
    for (BB *b = bb_first; b != NULL; b = b->next) {
        if (!reachable[b->num]) {
            TAC *t = b->tac_entrance;
            while (t != NULL) {
                t->op = TAC_NOP;
                t->a = t->b = t->c = NULL;
                if (t == b->tac_exit)
                    break;
                t = t->next;
            }
        }
    }
}


// 局部优化: 复制传播
void copy_propagation(){
	BB *cur_bb;
	for(cur_bb = bb_first; cur_bb != NULL; cur_bb = cur_bb->next){
		copy_propagation_block(cur_bb);
	}
}

void copy_propagation_block(BB *bb){
	if(bb == NULL) return;
	COPY_PAIR *copies = NULL;
	for(TAC *cur = bb->tac_entrance; ; cur = cur->next){
		// 进行变量复制
		if(cur->b && (cur->b->type == SYM_VAR || cur->b->type == SYM_INT || cur->b->type == SYM_CHAR)){
			SYM *rep = pair_lookup(copies, cur->b);
			if(rep){
				cur->b = rep;
			}
		}
		if(cur->c && (cur->c->type == SYM_VAR || cur->c->type == SYM_INT || cur->c->type == SYM_CHAR)){
			SYM *rep = pair_lookup(copies, cur->c);
			if(rep)
				cur->c = rep;
		}

		// 函数调用很难说修改了什么变量，直接清空所有的拷贝表
		if(cur->op == TAC_CALL){
			pair_clear(&copies);
		}
		// 如果重新定义了变量a，那么清除与之有关的所有拷贝
		if(tac_defines_a(cur)){
			pair_kill_var(&copies, cur->a);
		}
		// 如果是一个简单赋值语句，则加入拷贝表
		if(cur->op == TAC_COPY && cur->a && cur->b
			&& (cur->a->type == SYM_VAR || cur->a->type == SYM_INT || cur->a->type == SYM_CHAR) 
			&& (cur->b->type == SYM_VAR || cur->b->type == SYM_INT || cur->b->type == SYM_CHAR)
			&& !cur->a->is_ptr && !cur->b->is_ptr){
				SYM *src = pair_lookup(copies, cur->b);
				if(!src)
					src = cur->b;
				pair_add(&copies, cur->a, src);
			}
		if(cur == bb->tac_exit)
			break;
	}
	// 退出函数的时候清空表
	pair_clear(&copies);
}

int tac_defines_a(TAC *t){
	if(t->a == NULL || t->a->type != SYM_VAR)
		return 0;
	switch(t->op){
		case TAC_ACTUAL:
        case TAC_OUTPUT:
        case TAC_GOTO:
        case TAC_IFZ:
        case TAC_LABEL:
        case TAC_VAR:
        case TAC_FORMAL:
        case TAC_STRUCT:
        case TAC_CASE:
        case TAC_DEFAULT:
        case TAC_FUNC:
        case TAC_RETURN:
		    return 0;
		default:
			return 1;
	}
}

void pair_clear(COPY_PAIR **phead){
	COPY_PAIR *p = *phead;
	while(p != NULL){
		COPY_PAIR *next = p->next;
		free(p);
		p = next;
	}
	*phead = NULL;
}

void pair_add(COPY_PAIR **phead, SYM *dst, SYM *src){
	if(dst == NULL || src == NULL)
		return;
	if(dst->type != SYM_VAR && dst->type != SYM_INT && dst->type != SYM_CHAR 
	|| src->type != SYM_VAR && src->type != SYM_INT && src->type != SYM_CHAR)
		return;
	if(dst->is_ptr || src->is_ptr)
		return;
	
	pair_kill_var(phead, dst);

	COPY_PAIR *node = (COPY_PAIR *)malloc(sizeof(COPY_PAIR));
	node->dst = dst;
	node->src = src;
	node->next = *phead;
	*phead = node;
}

void pair_kill_var(COPY_PAIR **phead, SYM *var){
	COPY_PAIR *p = *phead, *prev = NULL;
	while(p){
		COPY_PAIR *next = p->next;
		if(p->dst == var || p->src == var){
			if(prev == NULL)
				*phead = next;
			else
				prev->next = next;
			free(p);
		}
		else{
			prev = p;
		}
		p = next;
	}	
}

SYM *pair_lookup(COPY_PAIR *head, SYM *var){
	for(COPY_PAIR *p = head; p != NULL; p = p->next){
		if(p->dst == var)
			return p->src;
	}
	return NULL;
}

// 局部优化: 常量折叠
void constant_folding(){
	BB *cur;
	for(cur = bb_first; cur != NULL; cur = cur->next){
		constant_folding_block(cur);
	}
}
void constant_folding_block(BB *bb){
	for(TAC *cur = bb->tac_entrance; ; cur = cur->next){
		constant_fold(cur);
		// if(cur->op == TAC_COPY)
		// 	printf("COPY_SYM: %s(%d)\n", cur->a->name, cur->b->value );
		if(cur == bb->tac_exit)
			break;
	}
}
int constant_fold(TAC *t){
	if(t == NULL)
		return 0;
	
	if(t->op == TAC_ADD || t->op == TAC_SUB || t->op == TAC_MUL|| t->op == TAC_DIV){
		if(is_constant(t->b) && is_constant(t->c)){
			int result = 0;
			switch(t->op){
				case TAC_ADD:
					result = t->b->value + t->c->value;
					break;
				case TAC_SUB:
					result = t->b->value - t->c->value;
					break;
				case TAC_MUL:
					result = t->b->value * t->c->value;
					break;
				case TAC_DIV:
					if(t->c->value == 0){
						error("divide by zero!\n");
						return 0;
					}
					result = t->b->value / t->c->value;
					break;
			}



			t->b = mk_const(result);
			t->c = NULL;
			t->op = TAC_COPY;
			return 1;
		}
	}
	return 0;
}

int is_constant(SYM *s){
	return (s != NULL && (s->type == SYM_INT || s->type == SYM_CHAR));
}

// 局部优化: 公共子表达式删除
void common_subexpression_elimination(){
	BB *cur;
    for (cur = bb_first; cur != NULL; cur = cur->next) {
        common_subexpression_elimination_block(cur);
    }
}

void common_subexpression_elimination_block(BB *bb){
	EXPR_ENTRY *expr_table = NULL;

	for(TAC *t = bb->tac_entrance; ; t = t->next){
		if(is_expr(t)){
			TAC *found_tac = find_common_expr(expr_table, t);
			if(found_tac != NULL){
				t->b = found_tac->a;
				t->c = NULL;
				t->op = TAC_COPY;
			} 
			else{
				common_expr_add(&expr_table, t);
			}
		}

		if(t == bb->tac_exit)
			break;
	}

	EXPR_ENTRY *entry = expr_table;
	while(entry != NULL){
		EXPR_ENTRY *next = entry->next;
		free(entry);
		entry = next;
	}
}
void common_expr_add(EXPR_ENTRY **head, TAC *expr){
	EXPR_ENTRY *entry = (EXPR_ENTRY *)malloc(sizeof(EXPR_ENTRY));
	entry->tac = expr;
	entry->next = *head;
	*head = entry;
}
TAC *find_common_expr(EXPR_ENTRY *head, TAC *expr){
	for(EXPR_ENTRY *entry = head; entry != NULL; entry = entry->next){
		if(expr_equal(entry->tac, expr)){
			return entry->tac;
		}
	}
	return NULL;
}
int expr_equal(TAC *t1, TAC *t2){
	if(t1->op != t2->op)
		return 0;
	if(t1->b != t2->b || t1->c != t2->c)
		return 0;
	return 1;
}
int is_expr(TAC *t){
	return (t->op == TAC_ADD || t->op == TAC_SUB 
		||t->op == TAC_MUL || t->op == TAC_DIV);
}

// 局部优化: 无用赋值删除
void dead_store_elimination(){
	BB *cur;
	for(cur = bb_first; cur != NULL; cur = cur->next){
		dead_store_elimination_block(cur);
	}
}

int tac_is_def(TAC *t){
	if(t == NULL || t->a == NULL || t->a->type != SYM_VAR)
		return 0;
	switch(t->op){
		case TAC_COPY:
		case TAC_ADD:
		case TAC_SUB:
		case TAC_MUL:
		case TAC_DIV:
		case TAC_NEG:
		case TAC_EQ:
		case TAC_NE:
		case TAC_LT:
		case TAC_LE:
		case TAC_GT:
		case TAC_GE:
		case TAC_ADDR:
		case TAC_LOAD:
		    return 1;
		default: 
			return 0;
	}
}

int tac_uses_var(TAC *t, SYM *v) {
    if (t == NULL || v == NULL)
        return 0;

    switch (t->op) {
        case TAC_ADD:
        case TAC_SUB:
        case TAC_MUL:
        case TAC_DIV:
        case TAC_EQ:
        case TAC_NE:
        case TAC_LT:
        case TAC_LE:
        case TAC_GT:
        case TAC_GE:
        case TAC_COPY:
        case TAC_ADDR:
        case TAC_LOAD:
        case TAC_IFZ:
            // 这些操作里，变量只能出现在 b / c 上
            if (t->b == v || t->c == v)
                return 1;
            break;

        case TAC_INPUT:
            // input a
            if (t->a == v)
                return 1;
            break;

        case TAC_STORE:
            // *a = b，或数组等场景，三元都有可能用到 v
            if (t->a == v || t->b == v || t->c == v)
                return 1;
            break;

        case TAC_OUTPUT:
            // output a
            if (t->a == v)
                return 1;
            break;

        case TAC_RETURN:
        case TAC_ACTUAL:
            // return a / actual a 也都是“读 a 的值”
            if (t->a == v)
                return 1;
            break;

        case TAC_GOTO:
        case TAC_LABEL:
        case TAC_ENDFUNC:
        case TAC_VAR:
        case TAC_FORMAL:
        case TAC_BEGINFUNC_INT:
        case TAC_BEGINFUNC_CHAR:
        case TAC_NOP:
        case TAC_STRUCT:
        case TAC_CASE:
        case TAC_DEFAULT:
        case TAC_CALL:
            // 这些对普通变量 v 没有直接“使用”
            break;

        default:
            break;
    }

    return 0;
}



// 检查变量是否在控制流图中被使用
int is_var_used_in_cfg(SYM *var, BB *bb) {
    // 需要进行深度优先搜索（DFS）遍历控制流图，找出所有从当前基本块开始的路径
    int reachable[BBMAX] = {0};  // 标记哪些基本块是可达的

    // 从当前基本块出发，遍历整个控制流图
    dfs_mark_bb(bb, reachable);

    // 遍历所有可达的基本块，检查变量是否被使用
    for (int i = 0; i < BBMAX; i++) {
        if (reachable[i]) {
			BB *b = bb_first;
            for(int j = 0; j < i; j++){
				b = b -> next;
			}
			if(b == bb){
				continue;
			}
            // 遍历该基本块内的所有TAC
            for (TAC *t = b->tac_entrance; t != NULL; t = t->next) {
                if (tac_uses_var(t, var)) {
                    return 1;  // 如果找到了变量的使用，返回1
                }
            }
        }
    }

    return 0;  // 如果没有找到变量的使用，返回0
}

void dead_store_elimination_block(BB *bb){
	if(bb == NULL)
		return ;
	TAC *t;
	for(t = bb->tac_entrance; ; t = t->next){
		if(!tac_is_def(t) || t->a == NULL || t->a->type != SYM_VAR){
			if(t == bb->tac_exit)
				break;
			continue;
		}

		SYM *var = t->a;
		TAC *s = t->next;
		int can_kill = 0;
		int flag = 0;

		// printf("!SYM: %s\n", var->name);
		//  检测在当前基本块中是否存在相连两个赋值语句
		if(t != bb->tac_exit){
			while(s != NULL){
				if(s == bb->tac_exit){
					if(tac_uses_var(s, var)){
						// printf("A\n");
						can_kill = 0;
						flag = 1;
					}
					break;
				}

				
				if(tac_is_def(s)){
					if(tac_uses_var(s, var)){
						can_kill = 0;
						flag = 1;
						// printf("tac_def: %s ", s->a->name);
						// printf("B\n");
						break;
					}
					else if(s->a == var){
						can_kill = 1;
						// printf("C\n");
						break;
					}
					
				}

				s = s->next;
			}
		}

		// 检测是否在后面使用过
		s = t->next;
		if(!flag && !can_kill){
			// 检查在当前块中的使用情况
			// printf("SYM: %s\n", var->name);
			int use_flag = 0;
			if(s != bb->tac_exit){
				while(s != NULL){
					if(s == bb->tac_exit){
						if(tac_uses_var(s, var)){
							use_flag = 1;
						}
						break;
					}

					if(tac_uses_var(s, var)){
						use_flag = 1;
						break;
					}

					s = s->next;
				}
			}

			// if(use_flag == 1){
			// 	printf("flag=1: %s", var->name);
			// }

			if(!use_flag && !flag && !can_kill){
				// 检查这个变量在控制流图中的使用情况
				if (!is_var_used_in_cfg(var, bb)) {
					// 如果该变量在控制流图中没有被使用，删除该赋值
					can_kill = 1;
				}
			}

		}

		if(can_kill){
			t->op =TAC_NOP;
			t->a = t->b =t->c = NULL;
		}

		if(t == bb->tac_exit)
			break;
	}
}


void rebuild_cfg_and_bb_after_hoisting() {
    // 清空现有的基本块和控制流图
    bb_count = 0;
    bb_first = bb_last = NULL;
    for (int i = 0; i < BBMAX; i++) {
        bb_succ[i] = NULL;
    }

    // 重新构建基本块
    bb_build();

    // 重新构建控制流图
    cfg_build();
}

// 全局优化: 代码外提
void loop_invariant_code_motion(){
	BB *b;
    for (b = bb_first; b != NULL; b = b->next) {
        TAC *exit = b->tac_exit;
        if (exit == NULL) continue;

        if (exit->op == TAC_GOTO && exit->a) {
            BB *target = find_bb_by_label(exit->a);
            if (target && target->num <= b->num) {
                int header_num = target->num;
                int latch_num = b->num;

                hoist_loop(target, header_num, latch_num);
                // 重新构建基本块和控制流图
                rebuild_cfg_and_bb_after_hoisting();
            }
        }
    }
}

void hoist_loop(BB *header, int begin_num, int end_num){
	if (header == NULL) return;

    BB *b;

    for (b = bb_first; b != NULL; b = b->next) {
        if (b->num < begin_num || b->num > end_num) continue;

        TAC *t;
        for (t = b->tac_entrance; ; t = t->next) {

            if (t->op == TAC_ADD || t->op == TAC_SUB ||
                t->op == TAC_MUL || t->op == TAC_DIV ||
                t->op == TAC_NEG 
				|| t->op == TAC_COPY
			) {

                if (t->a == NULL || t->a->type != SYM_VAR) {
                    /* 不是 a = ... 这种形式 */
                } else {
                    SYM *a = t->a;
                    SYM *b_sym = t->b;
                    SYM *c_sym = t->c;

                    /* 操作数要是循环不变量 */
                    if (is_loop_invariant_operand(b_sym, begin_num, end_num) &&
                        is_loop_invariant_operand(c_sym, begin_num, end_num)) {

                        /* a 不能在循环内“先用后定” */
						if(t->op == TAC_COPY ){
							if (!is_used_in_loop(a, begin_num, end_num)) {
								hoist_instruction(header, t);
							}
						}
							
                        else if (!has_earlier_use_in_loop(a, t, begin_num, end_num)) {
                            hoist_instruction(header, t);
                        }
                    }
                }
            }

            if (t == b->tac_exit) break;
        }
    }
}

void hoist_instruction(BB *header, TAC *t){
	if (header == NULL || t == NULL) return;

    TAC *insert_before = header->tac_entrance;  /* 一般是 label */
    if (insert_before == NULL) return;

    /* 复制一条新的 TAC，插入到 header 入口之前, ？？？header的入口地址需要更改吗？？？ */
    TAC *new_t = mk_tac(t->op, t->a, t->b, t->c);

    TAC *prev = insert_before->prev;
    new_t->prev = prev;
    new_t->next = insert_before;
    insert_before->prev = new_t;
    if (prev) {
        prev->next = new_t;
    } else {
        /* 说明 header 是整个 TAC 链表的第一条 */
        tac_first = new_t;
    }

    /* 把原来的那条语句改成 NOP */
    t->op = TAC_NOP;
    t->a = t->b = t->c = NULL;
}

// void hoist_instruction(BB *header, TAC *t){
// 	if (header == NULL || t == NULL) return;

//     TAC *insert_before = header->tac_entrance;  /* 一般是 label */
//     if (insert_before == NULL) return;

//     SYM *a = t->a;
//     TAC *old_decl = NULL;

//     /* 如果 t 前面紧挨着的是 TAC_VAR 且声明的是同一个符号，
//        则认为这是这个临时变量的定义，一起外提 */
//     if (a != NULL && t->prev != NULL &&
//         t->prev->op == TAC_VAR && t->prev->a == a) {
//         old_decl = t->prev;
//     }

//     /* 先构造新指令（放在循环入口前） */
//     TAC *new_decl = NULL;
//     if (old_decl != NULL) {
//         new_decl = mk_tac(TAC_VAR, a, NULL, NULL);
//     }
//     TAC *new_t = mk_tac(t->op, a, t->b, t->c);

//     /* 把 new_decl / new_t 插到 header->tac_entrance 之前 */
//     TAC *prev = insert_before->prev;

//     if (new_decl != NULL) {
//         /* prev -> new_decl -> new_t -> insert_before */
//         new_decl->prev = prev;
//         if (prev) {
//             prev->next = new_decl;
//         } else {
//             /* header 是整个链表的第一条 */
//             tac_first = new_decl;
//         }

//         new_decl->next = new_t;
//         new_t->prev = new_decl;
//     } else {
//         /* 没有要一起外提的声明，只插入运算 */
//         new_t->prev = prev;
//         if (prev) {
//             prev->next = new_t;
//         } else {
//             tac_first = new_t;
//         }
//     }

//     new_t->next = insert_before;
//     insert_before->prev = new_t;

//     /* 把原来的运算指令改成 NOP */
//     t->op = TAC_NOP;
//     t->a  = t->b = t->c = NULL;

//     /* 如果有对应的临时变量声明，也改成 NOP */
//     if (old_decl != NULL) {
//         old_decl->op = TAC_NOP;
//         old_decl->a  = old_decl->b = old_decl->c = NULL;
//     }
// }

int has_earlier_use_in_loop(SYM *a, TAC *t_def, int begin_num, int end_num){
	if (a == NULL) return 0;

    BB *b;
    int seen_def = 0;

    for (b = bb_first; b != NULL; b = b->next) {
        if (b->num < begin_num || b->num > end_num) continue;

        TAC *t;
        for (t = b->tac_entrance; ; t = t->next) {
            if (t == t_def) {
                /* 从这一条开始，后面就不算“早于定义”了 */
                seen_def = 1;
            }

            if (!seen_def) {
                /* 在遇到定义之前，如果有地方用到了 a，就不能外提 */
                if (t->b == a || t->c == a) {
                    return 1;
                }
            }

            if (t == b->tac_exit) break;
        }
    }

    return 0;
}

int is_loop_invariant_operand(SYM *s, int begin_num, int end_num){
	if (s == NULL) return 1;          
    if (is_constant(s)) return 1;      

    /* 普通变量：在循环内部不被重新定义，则视作循环不变量 */
    if (s->type == SYM_VAR || s->type == SYM_INT || s->type == SYM_CHAR) {
        if (!is_defined_in_loop(s, begin_num, end_num)) {
            return 1;
        }
    }
    return 0;
}

int is_defined_in_loop(SYM *s, int begin_num, int end_num){
	// printf("SYM: %s",s->name);
	// printf("[%d, %d]", begin_num, end_num);
	if (s == NULL) return 0;

    BB *b;
    for (b = bb_first; b != NULL; b = b->next) {
        if (b->num < begin_num || b->num > end_num) continue;

        TAC *t;
        for (t = b->tac_entrance; ; t = t->next) {
            if (tac_is_def(t) && t->a == s) {
				// printf("\t1\n");
                return 1;
            }
            if (t == b->tac_exit) break;
        }
    }
	// printf("\t0\n");
    return 0;
}

int is_used_in_loop(SYM *a, int begin_num, int end_num){
    if (a == NULL) return 0;

    for (BB *b = bb_first; b != NULL; b = b->next) {
        if (b->num < begin_num || b->num > end_num) continue;

        for (TAC *t = b->tac_entrance; ; t = t->next) {
            // 注意：这里算“读(use)”：出现在 b/c 上
            if (t->b == a || t->c == a) return 1;

            if (t == b->tac_exit) break;
        }
    }
    return 0;
}

/* 全局优化：把所有 TAC_VAR 提到各自作用域开头 */
void detach_tac(TAC *t)
{
    if (t == NULL) return;

    if (t->prev)
        t->prev->next = t->next;
    else
        tac_first = t->next;

    if (t->next)
        t->next->prev = t->prev;
    else
        tac_last = t->prev;

    t->prev = t->next = NULL;
}

/* 把 [vars_head .. vars_tail] 这一段链表接到链表最前面 */
void prepend_var_list(TAC *vars_head, TAC *vars_tail)
{
    if (vars_head == NULL) return;

    if (tac_first) {
        vars_tail->next = tac_first;
        tac_first->prev = vars_tail;
    } else {
        tac_last = vars_tail;
    }
    tac_first = vars_head;
}

/* 把 [vars_head .. vars_tail] 插入到 insert_after 之后 */
void insert_var_list_after(TAC *insert_after, TAC *vars_head, TAC *vars_tail)
{
    if (vars_head == NULL || insert_after == NULL) return;

    TAC *old_next = insert_after->next;

    insert_after->next = vars_head;
    vars_head->prev = insert_after;

    vars_tail->next = old_next;
    if (old_next)
        old_next->prev = vars_tail;
    else
        tac_last = vars_tail;
}

/* 1) 处理全局作用域：把所有全局 TAC_VAR 提到整个程序最开头 */
void hoist_global_vars()
{
    TAC *vars_head = NULL, *vars_tail = NULL;

    TAC *cur = tac_first;
    while (cur != NULL) {
        /* 碰到函数开头就认为全局部分结束 */
        if (cur->op == TAC_BEGINFUNC_INT || cur->op == TAC_BEGINFUNC_CHAR)
            break;

        TAC *next = cur->next;

        if (cur->op == TAC_VAR) {
            /* 从主链表中摘掉 cur，挂到 vars_* 链表尾部 */
            detach_tac(cur);

            if (vars_tail) {
                vars_tail->next = cur;
                cur->prev = vars_tail;
            } else {
                vars_head = cur;
                cur->prev = NULL;
            }
            cur->next = NULL;
            vars_tail = cur;
        }

        cur = next;
    }

    /* 把收集到的全局变量声明插到程序最前面 */
    if (vars_head)
        prepend_var_list(vars_head, vars_tail);
}

/* 2) 处理每个函数：把函数内部的所有 TAC_VAR 提到函数头 (BEGINFUNC/FORMAL 之后) */
void hoist_local_vars()
{
    TAC *cur = tac_first;

    while (cur != NULL) {
        /* 找函数的 BEGINFUNC 标记 */
        if (cur->op == TAC_BEGINFUNC_INT || cur->op == TAC_BEGINFUNC_CHAR) {
            TAC *beginfunc = cur;

            /* 往后找到对应的 ENDFUNC，确定函数边界 */
            TAC *end = beginfunc;
            while (end != NULL && end->op != TAC_ENDFUNC) {
                end = end->next;
            }
            if (end == NULL) {
                /* 理论上不该发生，语法树有问题时直接退出循环 */
                break;
            }

            /* insert_after 一开始指向 BEGINFUNC，
               然后跳过紧跟其后的 FORMAL，把插入点挪到最后一个 FORMAL 上 */
            TAC *insert_after = beginfunc;
            TAC *scan = beginfunc->next;
            while (scan != NULL && scan != end && scan->op == TAC_FORMAL) {
                insert_after = scan;
                scan = scan->next;
            }

            /* 从 insert_after->next 到 end 之间，收集所有 TAC_VAR */
            TAC *vars_head = NULL, *vars_tail = NULL;
            TAC *body_cur = insert_after->next;

            while (body_cur != NULL && body_cur != end) {
                TAC *next = body_cur->next;

                if (body_cur->op == TAC_VAR) {
                    detach_tac(body_cur);

                    if (vars_tail) {
                        vars_tail->next = body_cur;
                        body_cur->prev = vars_tail;
                    } else {
                        vars_head = body_cur;
                        body_cur->prev = NULL;
                    }
                    body_cur->next = NULL;
                    vars_tail = body_cur;
                }

                body_cur = next;
            }

            /* 把收集到的局部变量声明统一插到 BEGINFUNC/FORMAL 后边 */
            if (vars_head)
                insert_var_list_after(insert_after, vars_head, vars_tail);

            /* 跳到这个函数的 ENDFUNC 之后继续处理下一个函数 */
            cur = end->next;
            continue;
        }

        cur = cur->next;
    }
}

/* 对外接口：把所有变量的 TAC_VAR 提到“各自作用域开头” */
void hoist_var_tac()
{
    hoist_global_vars();  /* 程序最前面：全局变量声明 */
    hoist_local_vars();   /* 每个函数内部：局部变量 / 临时变量声明 */
}

/* 判断变量 v 是否在 start 之后的 TAC 中被使用 */
static int is_var_used_after(TAC *start, SYM *v)
{
    if (v == NULL) return 0;

    for (TAC *t = start; t != NULL; t = t->next) {
        if (tac_uses_var(t, v)) {
            return 1;
        }
        /* 临时变量作用域通常只在函数内，
           遇到 ENDFUNC 就可以停了（更保守一点也可以不 break） */
        if (t->op == TAC_ENDFUNC) {
            break;
        }
    }
    return 0;
}


// 赋值优化
void apply_optimization() {
    TAC *cur = tac_first;
    while (cur != NULL && cur->next != NULL) {
        // 如果是加法和赋值模式，就进行优化
        optimize_add_assign(cur, cur->next);
        cur = cur->next;
    }
}



void optimize_add_assign(TAC *t1, TAC *t2) {
    if (t1 == NULL || t2 == NULL) return;

    /* 匹配形如：
       t1: tmp = a + b
       t2: a   = tmp
       的模式，此时 t1->b == t2->a
    */
    if ((t1->op == TAC_ADD || t1->op == TAC_SUB) &&
        t2->op == TAC_COPY &&
        t1->b == t2->a &&
        t2->b != NULL) {

        /* 中间变量是 t1->a（tmp） */
        SYM *tmp = t1->a;

        /* 如果 tmp 在 t2 之后还会被使用，就不要做优化 */
        if (tmp != NULL && is_var_used_after(t2->next, tmp)) {
            return;
        }

        /* 安全：tmp 之后不再使用，可以把两条合并成一条 */
        t2->op = t1->op;   /* ADD 或 SUB */
        t2->b  = t1->b;    /* a */
        t2->c  = t1->c;    /* b */

        /* 把原来的 tmp = a + b 删成 NOP */
        t1->op = TAC_NOP;
        t1->a = t1->b = t1->c = NULL;
    }
}
