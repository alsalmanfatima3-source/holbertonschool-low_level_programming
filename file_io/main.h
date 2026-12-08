#ifndef MAIN_H
#define MAIN_H

#include <stddef.h>
#include <sys/types.h>

int _putchar(char c);
ssize_t read_textfile(const char *filename, size_t letters);

int create_file(const char *filename, char *text_content);
int append_text_to_file(const char *filename, char *text_content);
void file_error(int code, char *name);
void checked_close(int fd);
void copy_data(int fd_in, int fd_out, char *name_in, char *name_out);
#endif
