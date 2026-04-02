typedef struct Var{
	char *name;
	int value; 
	struct Var* next;
}Var;

Var* find_var(char* name);
void add_var(char* name, int value);
void set_var(char* name, int value);
int get_var(char* name);
void free_var(char* name);

void print_var(Var* v_list);
