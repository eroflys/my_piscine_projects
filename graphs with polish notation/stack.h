#ifndef STACK_H
#define STACK_H

typedef struct node {
    char* data;
    struct node* next;
    struct node* prev;
} node;

typedef struct stack {
    struct node* root;
    struct node* last;
} stack;

typedef struct dnode {
    double data;
    struct dnode* next;
} dnode;

typedef struct double_stack {
    dnode* top;
} double_stack;

void init(stack* stack);
void push(stack* stack, char* value);
void pop(stack* stack);
void destroy(stack* stack);

void init_double_stack(double_stack* s);
void push_double(double_stack* s, double val);
double pop_double(double_stack* s);
void destroy_double_stack(double_stack* s);

#endif