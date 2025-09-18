#include "stack.h"

#include <stdlib.h>

void init(stack* stack) {
    stack->root = NULL;
    stack->last = NULL;
}

void push(stack* stack, char* value) {
    if (stack->last == NULL) {
        node* newNode = malloc(sizeof(node));
        newNode->data = value;
        newNode->prev = NULL;
        newNode->next = NULL;
        stack->root = newNode;
        stack->last = newNode;
    } else {
        node* newNode = malloc(sizeof(node));
        newNode->data = value;
        newNode->next = NULL;
        newNode->prev = stack->last;
        stack->last->next = newNode;
        stack->last = newNode;
    }
}

void pop(stack* stack) {
    if (stack->last == NULL) return;

    node* tmp = stack->last;
    if (stack->last->prev != NULL) {
        stack->last = stack->last->prev;
        stack->last->next = NULL;
    } else {
        stack->root = NULL;
        stack->last = NULL;
    }
    free(tmp->data);
    free(tmp);
}

void destroy(stack* stack) {
    node* current = stack->root;
    while (current != NULL) {
        node* toFree = current;
        current = current->next;
        free(toFree->data);
        free(toFree);
    }
    stack->root = NULL;
    stack->last = NULL;
}

void init_double_stack(double_stack* s) { s->top = NULL; }

void push_double(double_stack* s, double val) {
    dnode* new_node = malloc(sizeof(dnode));
    new_node->data = val;
    new_node->next = s->top;
    s->top = new_node;
}

double pop_double(double_stack* s) {
    if (s->top == NULL) return 0.0;
    dnode* tmp = s->top;
    double val = tmp->data;
    s->top = tmp->next;
    free(tmp);
    return val;
}

void destroy_double_stack(double_stack* s) {
    while (s->top) {
        dnode* tmp = s->top;
        s->top = tmp->next;
        free(tmp);
    }
}