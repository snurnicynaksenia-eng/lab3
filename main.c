#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>
#include "stack.h"
#include "fileio.h"
#include "sort.h"
#include "timer.h"

int main(int argc, char *argv[]) {
    //запуск с аргументом --file <имя_файла>
    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        print_file_history(argv[2]);
        return 0;
    }

    //запуск с аргументом --bench 
    if (argc == 2 && strcmp(argv[1], "--bench") == 0) {
        int sizes[] = {500, 1000, 2500, 5000, 7500, 10000, 15000};
        int num_files = 7;

        printf("Элементов\tПрямое включение (сек)\tСлиянием (сек)\n");
        printf("----------------------------------------------------------\n");

        for (int i = 0; i < num_files; i++) {
            char filename[64];
            sprintf(filename, "test_%d.txt", sizes[i]);

            Stack s1, s2;
            init(&s1);
            init(&s2);

            if (!load_stack(&s1, filename) || !load_stack(&s2, filename)) {
                printf("Файл %s не найден! Сначала запустите gen_data.exe\n", filename);
                return 1;
            }

            //сортировка прямым включением
            clock_t t1_start = clock();
            insertion_sort(&s1);
            clock_t t1_end = clock();

            //сортировка слиянием
            clock_t t2_start = clock();
            merge_sort(&s2);
            clock_t t2_end = clock();

            printf("%d\t\t%.6f\t\t%.6f\n",
                   sizes[i],
                   get_time_sec(t1_start, t1_end),
                   get_time_sec(t2_start, t2_end));

            clear(&s1);
            clear(&s2);
        }
        return 0;
    }

    //режим с вводом с клавиатуры
    char answer[16];
    while (1) {
        Stack s;
        init(&s);
        int has_error = 0;

        while (1) {
            clear(&s);
            has_error = 0;

            printf("\nВведите целые числа через пробел:\n");
            char line[4096];
            if (fgets(line, sizeof(line), stdin) == NULL) return 0;

            char *word = strtok(line, " \t\n");
            if (word == NULL) {
                printf("Ошибка: вы ничего не ввели. Попробуйте заново.\n");
                continue;
            }

            while (word != NULL) {
                char *endptr;
                errno = 0;
                long val = strtol(word, &endptr, 10);

                if (*endptr != '\0' || errno == ERANGE || val < INT_MIN || val > INT_MAX) {
                    printf("Ошибка: '%s' не является корректным целым числом (или слишком большое). Введите ряд заново!\n", word);
                    has_error = 1;
                    break;
                }

                push(&s, (int)val);
                word = strtok(NULL, " \t\n");
            }

            if (!has_error) break;
        }

        printf("Исходный стек:        ");
        print_stack(&s);
        save_stack(&s, "sorted.txt", "w");

        clock_t start = clock();
        insertion_sort(&s);
        clock_t end = clock();

        printf("Отсортированный стек: ");
        print_stack(&s);
        save_stack(&s, "sorted.txt", "a");
        printf("Время сортировки: %.6f сек. (Сохранено в sorted.txt)\n", get_time_sec(start, end));

        clear(&s);

        printf("\nПовторить работу? (y - да, n - выход): ");
        if (fgets(answer, sizeof(answer), stdin) == NULL) break;
        if (answer[0] != 'y' && answer[0] != 'Y') break;
    }

    return 0;
}
