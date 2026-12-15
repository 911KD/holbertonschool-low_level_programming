#ifndef MAIN_H
#define MAIN_H

#include <sys/types.h>

int _putchar(char c);

/* task 0 */
ssize_t read_textfile(const char *filename, size_t letters);

/* task 1 */
int create_file(const char *filename, char *text_content);

/* task 2 */
int append_text_to_file(const char *filename, char *text_content);

/* task 3 */
void close_file(int file);
void copy_content(int file_from, int file_to, char *name_from, char *name_to);

#endif
