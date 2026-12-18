#include <stdio.h>
#include "fileio.h"

void save_stack(Stack *s, const char *filename, const char *mode) {
    FILE *f = fopen(filename, mode);
    if (f == NULL) {
        printf("Ошибка открытия файла!\n");
        return;
    }

    Stack temp;
    init(&temp);

     while (!is_empty(s)) {
        int val = pop(s).data;
        fprintf(f, "%d ", val);
        push(&temp, val);
    }
    fprintf(f, "\n");
    fclose(f);

    while (!is_empty(&temp)) {
        push(s, pop(&temp).data);
    }
}

void print_file_history(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Файл %s не найден.\n", filename);
        return;
    }
    char line[4096];
    if (fgets(line, sizeof(line), f)) printf("Исходный ряд из файла:        %s", line);
    if (fgets(line, sizeof(line), f)) printf("Отсортированный ряд из файла: %s", line);
    fclose(f);
}

int load_stack(Stack *s, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) return 0;
    int val;
    while (fscanf(f, "%d", &val) == 1) {
        push(s, val);
    }
    fclose(f);
    return 1;
}
