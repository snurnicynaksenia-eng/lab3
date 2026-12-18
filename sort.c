#include <stdlib.h>
#include "sort.h"

//сортировка прямым включением
void insertion_sort(Stack *s) {
    Stack sorted;
    init(&sorted);

    while (!is_empty(s)) {
        int curr = pop(s).data;
        while (!is_empty(&sorted)) {
            int top_val = pop(&sorted).data;
            if (top_val > curr) {
                push(s, top_val);
            } else {
                push(&sorted, top_val);
                break;
            }
        }
        push(&sorted, curr);
    }

    while (!is_empty(&sorted)) {
        push(s, pop(&sorted).data);
    }
}

static void merge_stacks(Stack *s, Stack *left, Stack *right) {
    Stack temp;
    init(&temp);

    int has_l = 0, has_r = 0;
    int l_val = 0, r_val = 0;

    if (!is_empty(left)) {
        l_val = pop(left).data;
        has_l = 1;
    }
    if (!is_empty(right)) {
        r_val = pop(right).data;
        has_r = 1;
    }

    while (has_l && has_r) {
        if (l_val <= r_val) {
            push(&temp, l_val);
            if (!is_empty(left)) {
                l_val = pop(left).data;
            } else {
                has_l = 0;
            }
        } else {
            push(&temp, r_val);
            if (!is_empty(right)) {
                r_val = pop(right).data;
            } else {
                has_r = 0;
            }
        }
    }

    while (has_l) {
        push(&temp, l_val);
        if (!is_empty(left)) {
            l_val = pop(left).data;
        } else {
            has_l = 0;
        }
    }

    while (has_r) {
        push(&temp, r_val);
        if (!is_empty(right)) {
            r_val = pop(right).data;
        } else {
            has_r = 0;
        }
    }

    while (!is_empty(&temp)) {
        push(s, pop(&temp).data);
    }
}


//сортировка слиянием
void merge_sort(Stack *s) {
    if (is_empty(s)) return;

    int first = pop(s).data;
    if (is_empty(s)) {
        push(s, first);
        return;
    }
    push(s, first);

    Stack left, right;
    init(&left);
    init(&right);

    int toggle = 0;
    while (!is_empty(s)) {
        int val = pop(s).data;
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
