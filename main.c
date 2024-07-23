#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include "my_readline.h"


int main(int argc, char **argv) {
    int fd;
    if (argc == 1) {
        // No filename provided, read from standard input
        fd = STDIN_FILENO;
    } else if (argc == 2) {
        // Filename provided, read from the file
        char *filename = argv[1];
        fd = open(filename, O_RDONLY);
        if (fd == -1) {
            printf("Failed to open file\n");
            return 1;
        }
    } else {
        printf("Only one argument at a time is allowed\n");
        return 1;
    }

    char *str = NULL;

    if (init_my_readline() == -1) {
        if (fd != STDIN_FILENO) {
            close(fd);
        }
        return 1;
    }

    while ((str = my_readline(fd)) != NULL) {
        printf("%s\n", str);
        free(str);
    }

    cleanup_my_readline();

    if (fd != STDIN_FILENO) {
        close(fd);
    }

    return 0;
}
