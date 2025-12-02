#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "kernel/fs.h"
#include "kernel/stat.h"
#include "user/user.h"

#define MAX_STACK_SIZE 15
#define MAX_PATHNAME_SIZE 512

void
find(const char* name, const char* dir)
{
    int stack[MAX_STACK_SIZE], top = -1, fd;
    char pathname[MAX_PATHNAME_SIZE], *p = pathname;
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

    if (strlen(dir) + 2 > MAX_PATHNAME_SIZE) {
        fprintf(2, "error: starting directory pathname is too long\n");
        exit(1);
    }
    memmove(p, dir, strlen(dir));
    p += strlen(dir);
    if (p[-1] != '/') *p++ = '/';
    *p = '\0';

    while (top >= 0) {
        if (read(stack[top], &de, sizeof(de)) == sizeof(de)) { 
            if (de.name[0] == '.' || de.inum == 0) continue;

            char de_name[DIRSIZ + 1];
            memmove(de_name, de.name, DIRSIZ);
            de_name[DIRSIZ] = '\0';

            if (MAX_PATHNAME_SIZE - (p - pathname) - 2 < strlen(de_name)) {
                fprintf(2, "error: directory pathname too long\n");
                exit(1);
            }

            strcpy(p, de_name);
            p[strlen(de_name)] = '\0';

            if (strcmp(de_name, name) == 0) {
                printf("%s\n", pathname);
            }

            fd = open(pathname, O_RDONLY);
            if (fd == -1 || fstat(fd, &st) == -1 || st.type != T_DIR) {
                close(fd);
                *p = '\0';
                continue;
            }

            p += strlen(de_name);
            *p++ = '/';
            *p = '\0';

            if (top + 1 >= MAX_STACK_SIZE) {
                fprintf(2, "error: exceeded max dept size\n");
                exit(1);
            }
            stack[++top] = fd;
        }
        else {
            close(stack[top--]);
            for (p--; p > pathname && p[-1] != '/'; p--);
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
    if (argc < 3){
        fprintf(2, "usage: find <starting-directory> <filename>\n");
        exit(1);
    }
    find(argv[2], argv[1]);
    exit(0);
}