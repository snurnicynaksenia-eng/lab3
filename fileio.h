#ifndef FILEIO_H
#define FILEIO_H
#include "stack.h"

void save_stack(Stack *s, const char *filename, const char *mode);
void print_file_history(const char *filename);
int load_stack(Stack *s, const char *filename);

#endif
