#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

void init(Stack *s) {
    s->top = NULL;
}

int is_empty(const Stack *s) {
    return s->top == NULL;
}

void push(Stack *s, int value) {
    Node *new_node = malloc(sizeof(Node));
    new_node->data = value;
    new_node->next = s->top;
    s->top = new_node;
}

int pop(Stack *s, int *value) {
    if (is_empty(s)) return 0;
    Node *temp = s->top;
    *value = temp->data;
    s->top = temp->next;
    free(temp);
    return 1;
}

int peek(const Stack *s, int *value) {
    if (is_empty(s)) return 0;
    *value = s->top->data;
    return 1;
}

void clear(Stack *s) {
    int x;
    while (pop(s, &x));
}

void print_stack(Stack *s) {
    Node *p = s->top;
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}
