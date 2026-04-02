/* type of symbol */
#define SYM_UNDEF 0
#define SYM_VAR 1
#define SYM_FUNC 2
#define SYM_TEXT 3
#define SYM_INT 4
#define SYM_CHAR 5
#define SYM_LABEL 6
#define SYM_STRUCT 7

/* type of tac */ 
#define TAC_UNDEF 0 /* undefine */
#define TAC_ADD 1 /* a=b+c */
#define TAC_SUB 2 /* a=b-c */
#define TAC_MUL 3 /* a=b*c */
#define TAC_DIV 4 /* a=b/c */
#define TAC_EQ 5 /* a=(b==c) */
#define TAC_NE 6 /* a=(b!=c) */
#define TAC_LT 7 /* a=(b<c) */
#define TAC_LE 8 /* a=(b<=c) */
#define TAC_GT 9 /* a=(b>c) */
#define TAC_GE 10 /* a=(b>=c) */
#define TAC_NEG 11 /* a=-b */
#define TAC_COPY 12 /* a=b */
#define TAC_GOTO 13 /* goto a */
#define TAC_IFZ 14 /* ifz b goto a */
#define TAC_BEGINFUNC_INT 15 /* function begin */
#define TAC_BEGINFUNC_CHAR 16
#define TAC_ENDFUNC 17 /* function end */
#define TAC_LABEL 18 /* label a */
#define TAC_VAR 19 /* int a */
#define TAC_FORMAL 20 /* formal a */
#define TAC_ACTUAL 21 /* actual a */
#define TAC_CALL 22 /* a=call b */
#define TAC_RETURN 23 /* return a */
#define TAC_INPUT 24 /* input a */
#define TAC_OUTPUT 25 /* output a */
#define TAC_ADDR 26 /* a = &b */
#define TAC_LOAD 27 /* a = *b */
#define TAC_STORE 28 /* *a = b */
#define TAC_STRUCT 29 /* struct a */
#define TAC_CASE 30 /* case value (etc holds body TAC*) */
#define TAC_DEFAULT 31 /* default (etc holds body TAC*) */
#define TAC_FUNC 32
#define TAC_NOP 33

/*type of var*/
#define VAR_INT 1
#define VAR_CHAR 2
#define VAR_STRUCT 3

/* parameters of base block */
// 基本块的最大数量
#define BBMAX 100


typedef struct sym
{
	/*	
		type:SYM_VAR name:abc value:98 offset:-1
		type:SYM_VAR name:bcd value:99 offset:4
		type:SYM_LABEL name:L1/max			
		type:SYM_INT value:1			
		type:SYM_FUNC name:max address:1234		
		type:SYM_TEXT name:"hello" label:10
	*/
	// 记录这个符号的类型，变量、标签还是函数头等等等等
	int type;
	// 全局变量还是局部变量
	int scope; /* 0:global, 1:local */
	// 变量名
	char *name;
	// 变量类型
	int var_type; /* VAR_INT, VAR_CHAR, VAR_PTR*/
	// 变量是不是指针
	int is_ptr;
	// 变量在栈中的偏移量
	int offset;
	// 整型常量的值
	int value;
	// 数组元素个数
	int arr_size;
	// 数组的维数
	int dim_count;
	// 数组每一维的大小
	struct int_l *dim_list;

	/*struct*/
	// 链表，当SYM为一个struct类型的时候，struct_fields 指向他的字段。
	struct sym *struct_fields;
	// 若把字段链成表，struct_next 指向下一个字段
	struct sym *struct_next;
	// 若该 SYM 是一个变量且属于某 struct 类型，此处指向 struct 的 SYM 
	struct sym *struct_type;


	// 标签编号
	int label;
	// 函数的地址（三地址码的入口地址，指向一个三地址码，类似于头指针）
	struct tac *address; /* SYM_FUNC, 需要的是函数里面的过程 */	
	// 指向下一个符号
	struct sym *next;
	// 拓展部分
	struct exp *origin_addr_exp;
	void *etc;
} SYM;

typedef struct tac
{
	struct tac  *next;
	struct tac  *prev;
	// 操作符
	int op;
	// 三地址码的三个参数
	SYM *a;
	SYM *b;
	SYM *c;
	// 记录tac在哪个bb中
	int bb_num;
	// 拓展部分
	struct tac *case_body;
	void *etc;
} TAC;

// 用于记录表达式的
typedef struct exp
{
	struct exp *next; /* for argument list */
	// 计算出表达式所需要的所有指令的三地址码
	TAC *tac; /* code */
	// 记录表达式的计算结果
	SYM *ret; /* return value */
	/* 扩展部分 */
	void *etc;
} EXP;

// 建立基本块的数据结构
typedef struct bb
{
	// 指向下一个block
	struct bb *next;
	// 入口地址的三地址码
	TAC *tac_entrance;
	// 出口地址的三地址码
	TAC *tac_exit;
	// 基本块的编号
	int num;
	
} BB;

// 建立拷贝链表，用于复制传播阶段使用
typedef struct copy_pair{
	// 把src变成dst
	SYM *dst;
	SYM *src;
	struct copy_pair *next;
} COPY_PAIR;

// 建立表达式存储表，用于判断公共子表达式
typedef struct expr_entry {
    TAC *tac;              
    struct expr_entry *next;
} EXPR_ENTRY;

// 邻接表建边的数据结构
typedef struct edge
{
	struct edge *next;
	BB *to_bb;
} EDGE;

// 建立标签栈
typedef struct label_stack
{
	struct label_stack *next;
	int lable;
} LABEL;

// 整数链表
typedef struct int_l
{
	struct int_l *next;
	int val;
} INT_LIST;

/* global var */
extern FILE *file_x, *file_s;
extern int yylineno, scope, next_tmp, next_label, bb_count;
extern SYM *sym_tab_global, *sym_tab_local;
extern TAC *tac_first, *tac_last;
extern LABEL *break_stack, *continue_stack;
extern EDGE *bb_succ[BBMAX]; 

/* function */
void tac_init();
void tac_complete();
TAC *join_tac(TAC *c1, TAC *c2);
TAC *declare_var_type(TAC *var_list, int type, SYM *struct_sym);
void out_str(FILE *f, const char *format, ...);
void out_sym(FILE *f, SYM *s);
void out_tac(FILE *f, TAC *i);
SYM *mk_label(char *name);
SYM *mk_tmp(void);
SYM *mk_const(int n);
// SYM *mk_CHARconst(char* c);
SYM *mk_text(char *text);
SYM *mk_field_sym(char *name, int var_type);
SYM *mk_field_ptr_sym(char *name, int var_type);
SYM *mk_field_array_sym(char *name, int var_type, int size);
SYM *mk_field_struct_sym(char *name, SYM *struct_sym);
SYM *mk_field_struct_array_sym(char *name, SYM *struct_sym, int size);
EXP *do_field_array_access(EXP *base, char *fieldname, EXP *index_list);
TAC *do_field_array_store(EXP *base, char *fieldname, EXP *index_list, EXP *value);
TAC *mk_tac(int op, SYM *a, SYM *b, SYM *c);
EXP *mk_exp(EXP *next, SYM *ret, TAC *code);
char *mk_lstr(int i);
SYM *get_var(char *name); 
SYM *declare_func(char *name, int return_value);
TAC *declare_var(char *name);
TAC *declare_ptr_var(char *name);
TAC *declare_para(char *name);
TAC *declare_struct(char *name, SYM *field_list_head);
TAC *do_func(SYM *name, TAC *args, TAC *code);
TAC *do_assign(SYM *var, EXP *exp);
TAC *do_output(SYM *var);
TAC *do_input(SYM *var);
TAC *do_call(char *name, EXP *arglist);
EXP *do_addr(int addrop, EXP *exp);
EXP *do_deref(int derefop, EXP *exp);
EXP *arr2ptr1(SYM *var, EXP *index_exp);
TAC *do_store(EXP *addr, EXP *value);
TAC *do_if(EXP *exp, TAC *stmt);
TAC *do_test(EXP *exp, TAC *stmt1, TAC *stmt2);
TAC *do_while(EXP *exp, TAC *stmt);
TAC *do_for(TAC *init, EXP *test, TAC *step, TAC *stmt);
TAC *do_switch(EXP *exp, TAC *stmt);
TAC *do_break();
TAC *do_continue();
EXP *do_bin( int binop, EXP *exp1, EXP *exp2);
EXP *do_cmp( int binop, EXP *exp1, EXP *exp2);
EXP *do_un( int unop, EXP *exp);
EXP *do_call_ret(char *name, EXP *arglist);
INT_LIST *link_dim(INT_LIST *dim_list, int dim_size);
EXP *link_exp_dim(EXP *dim_list, EXP *dim_size);
void set_arr(SYM *var, INT_LIST *dim_list);
SYM *find_field(SYM *struct_sym, char *fieldname);
EXP *do_fieldaddr(EXP *base, SYM *field);
EXP *do_field_access(EXP *base, char *fieldname);
TAC *do_field_store(EXP *base, char *fieldname, EXP *value);
SYM *join_field_list(SYM *field_list , SYM *field);
int struct_size_bytes(SYM *struct_sym);
int elem_size_bytes(SYM *s);
int val_size_bytes(SYM *s);

void error(const char *format, ...);

// 基本块
void bb_build(void);

// 程序流图
void cfg_build();
void edge_build();
int is_func_label(SYM *lab);
BB *find_bb_by_label(SYM *lab);
void add_edge(BB *from, BB *to);



// 标签栈
void push_label(LABEL **stack, int lab);
void pop_label(LABEL **stack);
int top_label(LABEL **stack);

// debug函数
void print_sym(SYM *s);

// 局部优化: 复制传播
void copy_propagation(); // 主要函数
void copy_propagation_block(BB *bb); // 对某个基本块进行优化
int tac_defines_a(TAC *t); // 判断tac是不是一个赋值语句
void pair_clear(COPY_PAIR **phead); // 清空拷贝表
void pair_add(COPY_PAIR **phead, SYM *dst, SYM *src); // 添加拷贝表的元素
void pair_kill_var(COPY_PAIR **phead, SYM *var); // 删除某个变量
SYM *pair_lookup(COPY_PAIR *head, SYM *var); // 在拷贝表中查找某个变量

// 局部优化: 常量折叠
void constant_folding(); // 主要函数
void constant_folding_block(BB *bb); //对某个基本块进行优化
int constant_fold(TAC *t); // 执行常量折叠
int is_constant(SYM *s); // 判断一个符号是否是常量

// 局部优化: 公共子表达式删除
void common_subexpression_elimination(); // 主要函数
void common_subexpression_elimination_block(BB *bb);
void common_expr_add(EXPR_ENTRY **head, TAC *exp);
TAC *find_common_expr(EXPR_ENTRY *head, TAC *expr);
int expr_equal(TAC *t1, TAC *t2);
int is_expr(TAC *t);

// 局部优化: 无用赋值删除
void dead_store_elimination(); // 主要函数
int tac_is_def(TAC *t);
int tac_uses_var(TAC *t, SYM *v);
void dead_store_elimination_block(BB *bb);
int is_var_used_in_cfg(SYM *var, BB *bb);

// 全局优化: 死代码删除
void dfs_mark_bb(BB *b, int reachable[]);
void simplify_branch_conditions(); // 化简恒真/恒假的IFZ
void dead_code_elimination();

// 全局优化: 代码外提
void loop_invariant_code_motion();
void hoist_loop(BB *header, int begin_num, int end_num);
void hoist_instruction(BB *header, TAC *t);
int has_earlier_use_in_loop(SYM *a, TAC *t_def, int begin_num, int end_num);
int is_loop_invariant_operand(SYM *s, int begin_num, int end_num);
int is_defined_in_loop(SYM *s, int begin_num, int end_num);
int is_used_in_loop(SYM *a, int begin_num, int end_num);

/* 全局优化：把所有 TAC_VAR 提到各自作用域开头 */
void hoist_var_tac();
void hoist_local_vars();
void hoist_global_vars();
void insert_var_list_after(TAC *insert_after, TAC *vars_head, TAC *vars_tail);
void prepend_var_list(TAC *vars_head, TAC *vars_tail);
void detach_tac(TAC *t);

/* 赋值优化 */
void apply_optimization();
void optimize_add_assign(TAC *t1, TAC *t2);