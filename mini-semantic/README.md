mini.y先增加CHAR的token

tac.h添加#define SYM_CHAR 5

tac.c中添加
case SYM_CHAR:
/* Convert the char to string */
sprintf(str, "'%c'", s->value);
return str;

mini.I中添加  "char"  {  return CHAR;  }

