#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include "tac.h"
#include "mini.y.h"
#include "obj.h"

FILE *file_x, *file_s;

void error(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);
	exit(0);
}

void tac_list()
{
	out_str(file_x, "\n# tac list\n\n");
	
	TAC * cur;
	for(cur = tac_first; cur !=NULL; cur=cur->next)
	{
		out_str(file_x, "%p\t", cur);
		out_tac(file_x, cur);
		out_str(file_x, "\n");
	}
}

int main(int argc,   char *argv[])
{
	// 检测命令行参数
	if(argc != 2) error("usage: %s filename\n", argv[0]);
	
	char *input = argv[1];
	if(input[strlen(input)-1]!='m') error("%s does not end with .m\n", input);

	if(freopen(input, "r", stdin)==NULL) error("open %s failed\n", input);

	char *output=strdup(input);

	output[strlen(output)-1]='x';
	if((file_x=fopen(output,"w"))==NULL) error("open %s failed\n", output);

	output[strlen(output)-1]='s';
	if((file_s=fopen(output,"w"))==NULL) error("open %s failed\n", output);

	// 初始化tac模块，主要是去存储一些变量
	tac_init();
	// 语法分析，生成中间代码tac链表
	yyparse();


	hoist_var_tac();
	// 建立基本块
	bb_build();
	// 构建程序流图，分成三个部分，找到入口语句和出口语句，建立基本块，建立控制流边。
	cfg_build();



	/* 局部优化 */

	for(int i = 0; i < 10; i++){
		// 复制传播
		copy_propagation();
		// 常量折叠
		constant_folding();
		// 公共子表达式删除
		common_subexpression_elimination();
		// 无用赋值删除
		dead_store_elimination();

	/* 全局优化 */

		// 代码外提
		loop_invariant_code_motion();

		// 死代码删除
		simplify_branch_conditions();
		dead_code_elimination();

	}

	apply_optimization();
	

	tac_list();
	// 生成汇编代码
	tac_obj();

	while(sym_tab_global!=NULL){
		// print_sym(sym_tab_global);
		// printf("%d", sym_tab_global->var_type);
		// if(sym_tab_global->var_type == CHAR)
		// 	printf("CHAR\n");
		sym_tab_global=sym_tab_global->next;
	}

	fclose(file_s);
	fclose(file_x);

	return 0;
}
