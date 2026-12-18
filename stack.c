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
    if (new_node == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    new_node->data = value;
    new_node->next = s->top;
    s->top = new_node;
    return *new_node;
}

Node pop(Stack *s) {
    if (is_empty(s)) {
        fprintf(stderr, "Cannot pop an empty stack\n");
        exit(EXIT_FAILURE);
    }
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
