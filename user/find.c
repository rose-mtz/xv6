#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "kernel/param.h"
#include "kernel/fs.h"
#include "kernel/stat.h"
#include "user/user.h"

#define MAX_STACK_SIZE 15
#define MAX_PATHNAME_SIZE 512
#define MAX_ARG_SIZE 64

void
find(const char* name, const char* dir, int argc, char* argv[])
{
    char* pargs[MAXARG];
    char args[MAXARG][MAX_ARG_SIZE];
    int stack[MAX_STACK_SIZE], top = -1, fd;
    char pathname[MAX_PATHNAME_SIZE], *p = pathname, *prev_p = pathname;
    struct stat st;
    struct dirent de;

    fd = open(dir, O_RDONLY);
    if (fd == -1) {
        fprintf(2, "error: couldn't open %s\n", dir);
        exit(1);
    }
    if (fstat(fd, &st) == -1) {
        fprintf(2, "error: couldn't stat %s\n", dir);
        exit(1);
    }
    if (st.type != T_DIR) {
        fprintf(2, "error: starting directory is not directory\n");
        exit(1);
    }
    stack[++top] = fd;

    if (strlen(dir) + 1 > MAX_PATHNAME_SIZE) {
        fprintf(2, "error: starting directory pathname is too long\n");
        exit(1);
    }
    memmove(pathname, dir, strlen(dir));
    for (p += strlen(dir), *p = '\0'; p > pathname + 1 && p[-1] == '/'; *--p = '\0');

    if (argc + 2 > MAXARG) {
        fprintf(2, "error: too many arguments: %d\n", argc);
        exit(1);
    }
    for (int l, i = 0; i < argc; i++) {
        l = strlen(argv[i]);
        if (l + 1 > MAX_ARG_SIZE) {
            fprintf(2, "error: execute argument to large: %s\n", argv[i]);
            exit(1);
        }
        strcpy(args[i], argv[i]);
        args[i][l] = '\0';
        pargs[i] = args[i];
    }
    pargs[argc] = args[argc];
    pargs[argc + 1] = 0;

    while (top >= 0) {
        if (read(stack[top], &de, sizeof(de)) == sizeof(de)) {
            if (de.name[0] == '.' || de.inum == 0) continue;

            char de_name[DIRSIZ + 1];
            memmove(de_name, de.name, DIRSIZ);
            de_name[DIRSIZ] = '\0';

            if (MAX_PATHNAME_SIZE - (p - pathname) < strlen(de_name) + 2) {
                fprintf(2, "error: directory pathname too long\n");
                exit(1);
            }

            prev_p = p;
            if (p[-1] != '/') {
                *p++ = '/';
            }
            strcpy(p, de_name);
            p += strlen(de_name);
            *p = '\0';

            if (argc <= 0 && strcmp(de_name, name) == 0) {
                printf("%s\n", pathname);
            }
            if (argc > 0 && strcmp(de_name, name) == 0) {
                int id = fork();
                if (id < 0) {
                    fprintf(2, "error: couldn't fork\n");
                } else if (id == 0) {
                    int len = strlen(pathname);
                    if (len + 1 > MAX_ARG_SIZE) {
                        fprintf(2, "error: pathname to large for exec arg\n");
                    } else {
                        strcpy(args[argc], pathname);
                        args[argc][len] = '\0';
                        exec(pargs[0], pargs);
                    }
                } else {
                    if (wait(0) < 0) {
                        fprintf(2, "error: child exit error\n");
                    }
                }
            }

            if ((fd = open(pathname, O_RDONLY)) == -1 || fstat(fd, &st) == -1) {
                fprintf(2, "error: couldn't open or stat: %s\n", pathname);
                if (fd != -1) close(fd);
                p = prev_p;
                *p = '\0';
            }
            else if (st.type == T_DIR) {
                if (top + 1 >= MAX_STACK_SIZE) {
                    fprintf(2, "error: exceeded max depth\n");
                    exit(1);
                }
                stack[++top] = fd;
            } else {
                close(fd);
                p = prev_p;
                *p = '\0';
            }
        }
        else {
            close(stack[top--]);
            for (int i = 0; pathname[i] != '\0'; i++) {
                if (pathname[i] == '/') p = pathname + i;
            }
            *p = '\0';
        }
    }
}

// void
// find(const char* name, const char* dir)
// {
//     int fd = open(dir, O_RDONLY);
//     if (fd == -1) {
//         fprintf(2, "error: couldn't open %s\n", dir);
//         return;
//     }
//     struct stat st;
//     if (fstat(fd, &st) == -1) {
//         fprintf(2, "error: couldn't stat %s\n", dir);
//         return;
//     }
//     if (st.type != T_DIR) {
//         fprintf(2, "error: starting directory is not a directory\n");
//         return;
//     }
//     if (chdir(dir) == -1) {
//         fprintf(2, "error: couldn't chdir to %s\n", dir);
//         return;
//     };

//     struct dirent de;
//     while (read(fd, &de, sizeof(de)) == sizeof(de)) {
//         if (de.name[0] == '.' || de.inum == 0) continue; // NOTE: not sure why skip inum = 0, but it works

//         char cstr[DIRSIZ + 1];
//         memmove(cstr, de.name, DIRSIZ);
//         cstr[DIRSIZ] = '\0';

//         if (strcmp(cstr, name) == 0) {
//             printf("%s/%s\n", dir, name);
//         }
//         if (stat(cstr, &st) == -1) {
//             fprintf(2, "error: couldn't stat %s %d\n", cstr, st.ino);
//             continue;
//         }
//         if (st.type == T_DIR) {
//             find(name, cstr);
//         }
//     }

//     if (chdir("..") == -1) {
//         fprintf(2, "error: couldn't chdir to ..\n");
//         exit(1);
//     }
//     close(fd);
//     return;
// }

int
main(int argc, char *argv[])
{
    if (argc < 3 || argc == 4 || (argc > 4 && strcmp(argv[3], "-exec") != 0)){
        fprintf(2, "usage: find <starting-directory> <filename> [-exec <cmd> [arg0, ...]]\n");
        exit(1);
    }

    if (argc == 3){
        find(argv[2], argv[1], 0, 0);
    } else{
        find(argv[2], argv[1], argc - 4, &argv[4]);
    }

    exit(0);
}