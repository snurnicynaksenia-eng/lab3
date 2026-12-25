#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

void init(Stack *s) {
    s->top = NULL;
}

int is_empty(const Stack *s) {
    return s->top == NULL;
}

Node push(Stack *s, int value) {
    Node *new_node = malloc(sizeof(Node));
    new_node->data = value;
    new_node->next = s->top;
    s->top = new_node;
    return *new_node;
}

Node pop(Stack *s) {
    Node *temp = s->top;
    Node node = *temp;
    s->top = temp->next;
    node.next = NULL;
    free(temp);
    return node;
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
        int val = pop(s).data;
        printf("%d ", val);
        push(&temp, val);
    }
    printf("\n");

    while (!is_empty(&temp)) {
        push(s, pop(&temp).data);
    }
}
