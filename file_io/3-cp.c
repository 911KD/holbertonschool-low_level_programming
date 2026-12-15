#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "main.h"

#define BUFFER_SIZE 1024

/**
 * close_file - closes a file descriptor, and exits with 100 if it fails
 * @file: the file descriptor to close
 *
 * Return: nothing
 */
void close_file(int file)
{
	if (close(file) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", file);
		exit(100);
	}
}

/**
 * copy_content - copies everything from one file to another, 1024 bytes
 * at a time
 * @file_from: the file descriptor to read from
 * @file_to: the file descriptor to write to
 * @name_from: the name of the file we read from (for the error message)
 * @name_to: the name of the file we write to (for the error message)
 *
 * Return: nothing
 */
void copy_content(int file_from, int file_to, char *name_from, char *name_to)
{
	char buffer[BUFFER_SIZE];
	ssize_t bytes_read;
	ssize_t bytes_written;

	bytes_read = read(file_from, buffer, BUFFER_SIZE);
	while (bytes_read > 0)
	{
		bytes_written = write(file_to, buffer, bytes_read);
		if (bytes_written != bytes_read)
		{
			dprintf(STDERR_FILENO, "Error: Can't write to %s\n", name_to);
			exit(99);
		}
		bytes_read = read(file_from, buffer, BUFFER_SIZE);
	}

	if (bytes_read == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", name_from);
		exit(98);
	}
}

/**
 * main - copies the content of a file to another file
 * @argc: how many arguments the program got
 * @argv: the arguments (file_from and file_to)
 *
 * Return: 0 if everything worked
 */
int main(int argc, char *argv[])
{
	int file_from;
	int file_to;

	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		exit(97);
	}

	file_from = open(argv[1], O_RDONLY);
	if (file_from == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", argv[1]);
		exit(98);
	}

	file_to = open(argv[2], O_CREAT | O_WRONLY | O_TRUNC, 0664);
	if (file_to == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't write to %s\n", argv[2]);
		close_file(file_from);
		exit(99);
	}

	copy_content(file_from, file_to, argv[1], argv[2]);

	close_file(file_from);
	close_file(file_to);

	return (0);
}
