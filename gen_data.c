#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    // 10 размеров до 300 000 элементов
    int sizes[] = {500, 1000, 5000, 15000, 30000, 50000, 100000, 150000, 200000, 300000};
    int num_files = 10;

    srand((unsigned int)time(NULL));

    for (int i = 0; i < num_files; i++) {
        char filename[64];
        sprintf(filename, "test_%d.txt", sizes[i]);

        FILE *f = fopen(filename, "w");
        if (f == NULL) {
            printf("Ошибка создания файла %s\n", filename);
            return 1;
        }

        for (int j = 0; j < sizes[i]; j++) {
            fprintf(f, "%d ", (rand() % 20001) - 10000);
        }

        fclose(f);
        printf("Создан файл: %s (%d элементов)\n", filename, sizes[i]);
    }

    return 0;
}
