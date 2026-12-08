#include "main.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/**
 * file_error - prints a file error and exits
 * @code: exit status
 * @name: file name
 */
void file_error(int code, char *name)
{
	if (code == 98)
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", name);
	else
		dprintf(STDERR_FILENO, "Error: Can't write to %s\n", name);

	exit(code);
}

/**
 * checked_close - closes a file descriptor
 * @fd: file descriptor to close
 */
void checked_close(int fd)
{
	if (close(fd) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd);
		exit(100);
	}
}

/**
 * copy_data - copies file contents using a buffer
 * @fd_in: source file descriptor
 * @fd_out: destination file descriptor
 * @name_in: source file name
 * @name_out: destination file name
 */
void copy_data(int fd_in, int fd_out, char *name_in, char *name_out)
{
	char buffer[1024];
	ssize_t bytes_read, bytes_written, offset;

	while ((bytes_read = read(fd_in, buffer, 1024)) > 0)
	{
		offset = 0;
		while (offset < bytes_read)
		{
			bytes_written = write(fd_out, buffer + offset,
					      bytes_read - offset);
			if (bytes_written <= 0)
				file_error(99, name_out);

			offset += bytes_written;
		}
	}

	if (bytes_read == -1)
		file_error(98, name_in);
}

/**
 * main - copies the contents of one file to another
 * @argc: number of arguments
 * @argv: argument values
 *
 * Return: 0 on success
 */
int main(int argc, char **argv)
{
	int fd_in, fd_out;

	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		exit(97);
	}

	fd_in = open(argv[1], O_RDONLY);
	if (fd_in == -1)
		file_error(98, argv[1]);

	fd_out = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (fd_out == -1)
		file_error(99, argv[2]);

	copy_data(fd_in, fd_out, argv[1], argv[2]);
	checked_close(fd_in);
	checked_close(fd_out);

	return (0);
}
