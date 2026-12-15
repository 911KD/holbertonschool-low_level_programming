#ifndef MAIN_H
#define MAIN_H

#include <sys/types.h>

int _putchar(char c);

/* task 0 */
ssize_t read_textfile(const char *filename, size_t letters);

/* task 1 */
int create_file(const char *filename, char *text_content);

#endif
