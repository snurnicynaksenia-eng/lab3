#ifndef STACK_H
#define STACK_H

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *top;
} Stack;

void init(Stack *s);
int is_empty(const Stack *s);
void push(Stack *s, int value);
int pop(Stack *s, int *value);
int peek(const Stack *s, int *value);
void clear(Stack *s);
void print_stack(Stack *s);

#endif
