#include "kernel/fcntl.h"
#include "kernel/types.h"
#include "user/user.h"


int
main(int argc, char* argv[])
{
    char buffer[512];
    int fd, c;

    if (argc < 2){
        fprintf(2, "usage: tee <filename>\n");
        exit(1);
    }
    if ((fd = open(argv[1], O_WRONLY | O_TRUNC)) == -1) {
        fprintf(2, "error: could not open file: %s\n", argv[1]);
        exit(1);
    }

    while ((c = read(0, buffer, sizeof buffer)) > 0){
        if (write(fd, buffer, c) < c) fprintf(2, "error: could not properly write to file\n");
    }

    close(fd);
    exit(0);
}