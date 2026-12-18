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
Node push(Stack *s, int value);
Node pop(Stack *s);
void clear(Stack *s);
void print_stack(Stack *s);

#endif
