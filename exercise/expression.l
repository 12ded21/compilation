%{
#include <stdlib.h>
#include "y.tab.h"
%}

%option yylineno

%%

[0-9]+	{
			yylval = atoi(yytext);
			return INTEGER;
		}

"+"|"-"|"*"|"/"|"("|")"	{
							return *yytext;
						}

">"     {  return GT;  }
"<"		{  return LT;  }
">="    {  return GE;  }
"<="	{  return LE;  }
"=="    {  return EQ;  }
"!="	{  return NE;  }

[ \t\r\n]

.	{
		printf("lexical error: line %d\n", yylineno);
		exit(0);
	}

%%

int yywrap()
{
	return 1;
}

