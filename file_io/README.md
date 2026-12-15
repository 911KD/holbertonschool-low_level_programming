# File I/O

This is my Holberton project about working with files in C.
I use the system calls open, read, write and close to read and write files
through file descriptors, and I set file permissions when I create files.

## Files

- `main.h` : the prototypes
- `0-read_textfile.c` : reads a text file and prints it to the standard output
- `1-create_file.c` : creates a file (rw-------) and writes a text in it
- `2-append_text_to_file.c` : adds a text at the end of a file that already exists
- `3-cp.c` : a program that copies the content of a file to another file (like cp)

## How I compile

```
gcc -Wall -pedantic -Werror -Wextra -std=gnu89 0-main.c 0-read_textfile.c -o a
```
