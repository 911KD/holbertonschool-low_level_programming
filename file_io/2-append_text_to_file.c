#include <fcntl.h>
#include <unistd.h>
#include "main.h"

/**
 * append_text_to_file - adds a text at the end of a file
 * @filename: the name of the file
 * @text_content: the text to add, it can be NULL
 *
 * Return: 1 if it worked, -1 if it failed
 */
int append_text_to_file(const char *filename, char *text_content)
{
	int file;
	int length = 0;
	ssize_t letters_written;

	if (filename == NULL)
		return (-1);

	file = open(filename, O_WRONLY | O_APPEND);
	if (file == -1)
		return (-1);

	if (text_content == NULL)
	{
		close(file);
		return (1);
	}

	while (text_content[length] != '\0')
		length = length + 1;

	letters_written = write(file, text_content, length);
	close(file);

	if (letters_written != length)
		return (-1);

	return (1);
}
