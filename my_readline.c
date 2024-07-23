#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "my_readline.h"

int READLINE_READ_SIZE = 512;
char* global_buffer = NULL;

int init_my_readline() {
    if (global_buffer != NULL) {
        free(global_buffer);
    }
    global_buffer = (char*)malloc(READLINE_READ_SIZE * sizeof(char));
    if (!global_buffer) {
        printf("Unable to allocate buffer\n");
        return -1;
    }
    return 0;
}

void cleanup_my_readline() {
    if (global_buffer != NULL) {
        free(global_buffer);
        global_buffer = NULL;
    }
}

int reallocate_buffer(int position, int *buffer_size) {
    *buffer_size *= 2;
    char* new_buffer = (char*)malloc(*buffer_size * sizeof(char));
    if (!new_buffer) {
        printf("Unable to reallocate buffer\n");
        cleanup_my_readline();
        return -1;
    }
    for (int i = 0; i < position; i++) {
        new_buffer[i] = global_buffer[i];
    }
    free(global_buffer);
    global_buffer = new_buffer;
    return 0;
}

char* finalize_result(int position) {
    global_buffer[position] = '\0';
    char* result = (char*)malloc((position + 1) * sizeof(char));
    if (!result) {
        printf("Unable to allocate result buffer\n");
        cleanup_my_readline();
        return NULL;
    }
    for (int i = 0; i <= position; i++) {
        result[i] = global_buffer[i];
    }
    return result;
}

char* handle_read_error() {
    printf("Error reading the bytes\n");
    cleanup_my_readline();
    return NULL;
}

char* my_readline(int fd) {
    if (global_buffer == NULL) {
        if (init_my_readline() == -1) {
            return NULL;
        }
    }

    int buffer_size = READLINE_READ_SIZE;
    int position = 0;

    while (1) {
        char ch;
        ssize_t bytes_read = read(fd, &ch, 1);

        if (bytes_read == -1) {
            return handle_read_error();
        }

        if (bytes_read == 0) {
            if (position == 0) {
                return NULL; // EOF reached and no data read
            }
            break; // EOF reached but we have some data
        }

        if (ch == '\n') {
            break; // Newline reached
        }

        global_buffer[position++] = ch;

        if (position >= buffer_size) {
            if (reallocate_buffer(position, &buffer_size) == -1) {
                return NULL;
            }
        }
    }

    return finalize_result(position);
}
