#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    int t;

    if (argc <= 1){
        fprintf(2, "usage: sleep ticks\n");
        exit(1);
    }
    t = atoi(argv[1]);
    pause(t);
    exit(0);
}