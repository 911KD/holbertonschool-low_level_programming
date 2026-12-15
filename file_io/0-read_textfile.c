#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include "main.h"

/**
 * read_textfile - reads a text file and prints it to the standard output
 * @filename: the name of the file to read
 * @letters: how many letters to read and print
 *
 * Return: how many letters were read and printed, or 0 if something failed
 */
ssize_t read_textfile(const char *filename, size_t letters)
{
	int file;
	char *buffer;
	ssize_t letters_read;
	ssize_t letters_written;

	if (filename == NULL)
		return (0);

	file = open(filename, O_RDONLY);
	if (file == -1)
		return (0);

	buffer = malloc(sizeof(char) * letters);
	if (buffer == NULL)
	{
		close(file);
		return (0);
	}

	letters_read = read(file, buffer, letters);
	if (letters_read == -1)
	{
		free(buffer);
		close(file);
		return (0);
	}

	letters_written = write(STDOUT_FILENO, buffer, letters_read);

	free(buffer);
	close(file);

	if (letters_written != letters_read)
		return (0);

	return (letters_written);
}
