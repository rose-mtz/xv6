#include "kernel/fcntl.h"
#include "kernel/types.h"
#include "user/user.h"

#define TRUE 1
#define FALSE 0

// MIT's fizzbuzz...not so easy!

const char* separators = " -\r\t\n./,";

int
main(int argc, char *argv[])
{
    int found_starting_sep, num, fd, i;
    char c;

    if (argc <= 1){
        fprintf(2, "usage: sixfive filename ...\n");
        exit(1);
    }

    for (i = 1; i < argc; i++){
        fd = open(argv[i], O_RDONLY);
        if (fd < 0){
            fprintf(2, "error: could not open %s", argv[i]);
            exit(1);
        }
        found_starting_sep = TRUE;
        num = 0;
        while (read(fd, &c, 1) == 1){
            if (found_starting_sep){
                if (c >= '0' && c <= '9'){
                    num = (num * 10) + (c - '0');
                } else if (strchr(separators, c)){
                    if ((num != 0) && (num % 5 == 0 || num % 6 == 0))
                        printf("%d\n", num);
                    num = 0;
                    found_starting_sep = TRUE;
                } else { 
                    found_starting_sep = FALSE;
                }
            } else {
                found_starting_sep = (strchr(separators, c) != 0);
            }
        }
        if (found_starting_sep && ((num != 0) && (num % 5 == 0 || num % 6 == 0))){ // EOF is sep 
            printf("%d\n", num);
        }
        close(fd);
    }

    exit(0);
}


// LESSON LEARNED: 
    // 1. figure out all states
    // 2. then list/enumerate all possible combinations of state
    // 3. for each state combo. figure out what task it should do if it happened