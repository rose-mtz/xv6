#include "kernel/fcntl.h"
#include "kernel/types.h"
#include "kernel/fs.h"
#include "user/user.h"

/* Sand box to do quick expremints */

int 
main(int argc, char* argv[]) {
    // run:  echo cats/milk.txt
    char * cmd = "echo";
    char * arg0 = "cats/milk.txt";
    char* argv2[3] = {cmd, arg0, 0};

    int id = fork();
    if (id < 0) {
        fprintf(2, "error: couldn't fork\n");
    } else if (id == 0) {
        printf("executing: %s %s\n", argv2[0], argv2[1]);
        exec(argv2[0], argv2);
    } else {
        if (wait(0) < 0) {
            fprintf(2, "error: child exit error\n");
        } else {
            printf("child exited\n");
        }
    }
    exit(0);
}