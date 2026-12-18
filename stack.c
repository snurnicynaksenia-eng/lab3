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

int pop(Stack *s) {
    Node *temp = s->top;                                    
    int value = temp->data;                              
    s->top = temp->next;                                    
    free(temp);  
    return value;                                             
}

void clear(Stack *s) {
    while (!is_empty(s)) {                            
        pop(s);         
    }
}

void print_stack(Stack *s) {
    Stack temp;
    init(&temp);

    while (!is_empty(s)) {
        int val = pop(s);
        printf("%d ", val);
        push(&temp, val);
    }
    printf("\n");

    while (!is_empty(&temp)) {
        push(s, pop(&temp));
    }
}
