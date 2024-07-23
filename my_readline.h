#ifndef MY_READLINE_H
#define MY_READLINE_H

extern int READLINE_READ_SIZE;
int init_my_readline();
char* my_readline(int fd);
void cleanup_my_readline();
int reallocate_buffer(int position, int *buffer_size);
char* finalize_result(int position);
char* handle_read_error();

#endif