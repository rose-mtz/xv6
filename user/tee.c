#include "kernel/fcntl.h"
#include "kernel/types.h"
#include "user/user.h"


int
main(int argc, char* argv[])
{
    char buffer[512];
    int fd, c;

    if (argc != 2 && argc != 3){
        fprintf(2, "usage: tee [-a] <filename>\n");
        exit(1);
    }

    if (argc == 3){
        fd = open(argv[2], O_RDWR);
    } else{
        fd = open(argv[1], O_WRONLY | O_TRUNC | O_CREATE);
    }

    if (fd == -1) {
        fprintf(2, "error: could not open output file: %s\n", (argc == 3 ? argv[2] : argv[1]));
        exit(1);
    }

    if (argc == 3){
        while ((c = read(fd, buffer, sizeof buffer)) != 0){
            if (c == -1){
                fprintf(2, "error: could not read till end of output file\n");
                exit(1);
            }
        }
    }

    while ((c = read(0, buffer, sizeof buffer)) > 0){
        if (write(fd, buffer, c) < c) {
            fprintf(2, "error: could not properly write to output file\n");
            exit(1);
        }
    }

    close(fd);
    exit(0);
}