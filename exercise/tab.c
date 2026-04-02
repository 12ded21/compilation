#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tab.h"

Var* var_list = NULL;

Var* find_var(char* name){
    for(Var* v = var_list; v != NULL; v = v->next)
        if(strcmp(v->name, name) == 0)
            return v;
    return NULL;
}
void add_var(char* name, int value){
    Var* v = (Var*)malloc(sizeof(Var));
    // remember to free name later
    v->name = strdup(name);
    v->value = value;
    v->next = var_list;
    var_list = v;
}
void set_var(char* name, int value){
    Var* v = find_var(name);
    if(v != NULL)
        v->value = value;
    else
        add_var(name, value);
}
int get_var(char* name){
    Var* v = find_var(name);
    if(v != NULL)
        return v->value;
    else{
        fprintf(stderr, "Error: variable '%s' not found.\n", name);
        exit(EXIT_FAILURE);
    }
}
void free_var(char* name){
    Var* prev = NULL;
    for(Var* v = var_list; v != NULL; prev = v, v = v->next){
        if(strcmp(v->name, name) == 0){
            if(prev == NULL)
                var_list = v->next;
            else
                prev->next = v->next;
            free(v->name);
            free(v);
            return;
        }
    }
}

void print_var(Var* v_list){
    for(Var* v = v_list; v != NULL; v = v->next){
        printf("%s: %d\n", v->name, v->value);
    }
}
