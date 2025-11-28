#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "kernel/fs.h"
#include "kernel/stat.h"
#include "user/user.h"

void
find(const char* name, const char* dir)
{
    int fd = open(dir, O_RDONLY);
    if (fd == -1) {
        fprintf(2, "error: couldn't open %s\n", dir);
        return;
    }
    struct stat st;
    if (fstat(fd, &st) == -1) {
        fprintf(2, "error: couldn't stat %s\n", dir);
        return;
    }
    if (st.type != T_DIR) {
        fprintf(2, "error: starting directory is not a directory\n");
        return;
    }
    if (chdir(dir) == -1) {
        fprintf(2, "error: couldn't chdir to %s\n", dir);
        return;
    };

    struct dirent de;
    while (read(fd, &de, sizeof(de)) == sizeof(de)) {
        if (de.name[0] == '.' || de.inum == 0) continue; // NOTE: not sure why skip inum = 0, but it works

        char cstr[DIRSIZ + 1];
        memmove(cstr, de.name, DIRSIZ);
        cstr[DIRSIZ] = '\0';

        if (strcmp(cstr, name) == 0) {
            printf("%s/%s\n", dir, name);
        }
        if (stat(cstr, &st) == -1) {
            fprintf(2, "error: couldn't stat %s %d\n", cstr, st.ino);
            continue;
        }
        if (st.type == T_DIR) {
            find(name, cstr);
        }
    }

    if (chdir("..") == -1) {
        fprintf(2, "error: couldn't chdir to ..\n");
        exit(1);
    }
    close(fd);
    return;
}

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