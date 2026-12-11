#include <stdlib.h>
#include "sort.h"

//сортировка прямым включением
void insertion_sort(Stack *s) {
    Stack sorted;
    init(&sorted);

    int curr, top_val;

    while (pop(s, &curr)) {
        while (peek(&sorted, &top_val) && top_val > curr) {
            pop(&sorted, &top_val);
            push(s, top_val);
        }
        push(&sorted, curr);
    }

    while (pop(&sorted, &curr)) {
        push(s, curr);
    }
}

static void merge_stacks(Stack *s, Stack *left, Stack *right) {
    Stack temp;
    init(&temp);

    int l_val, r_val;

    while (!is_empty(left) && !is_empty(right)) {
        peek(left, &l_val);
        peek(right, &r_val);
        if (l_val <= r_val) {
            pop(left, &l_val);
            push(&temp, l_val);
        } else {
            pop(right, &r_val);
            push(&temp, r_val);
        }
    }

    while (pop(left, &l_val)) {
        push(&temp, l_val);
    }
    while (pop(right, &r_val)) {
        push(&temp, r_val);
    }

    while (pop(&temp, &l_val)) {
        push(s, l_val);
    }
}


//сортировка слиянием
void merge_sort(Stack *s) {
    if (is_empty(s)) return;

    int first;
    pop(s, &first);
    if (is_empty(s)) {
        push(s, first);
        return;
    }
    push(s, first);

    Stack left, right;
    init(&left);
    init(&right);

    int val;
    int toggle = 0;
    while (pop(s, &val)) {
        if (toggle == 0) {
            push(&left, val);
        } else {
            push(&right, val);
        }
        toggle = 1 - toggle;
    }

    merge_sort(&left);
    merge_sort(&right);

    merge_stacks(s, &left, &right);
}
