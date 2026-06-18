#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int flags = 0;

typedef char *Path;

#define SET_ALL_FLAG flags |= 1 << 0
#define SET_INFO_FLAG flags |= 1 << 1
#define GET_ALL_FLAG flags & (1 << 0)
#define GET_INFO_FLAG flags & (1 << 1)

void indent(const int n) { printf("%*s", n, ""); }

int is_valid_file(struct dirent *entry) {
    return strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0;
}

int is_hidden_file(struct dirent *entry) { return entry->d_name[0] == '.'; }

DIR *open_directory(const Path path) {
    DIR *dir = opendir(path);
    if (!dir) {
        return NULL;
    }
    return dir;
}

int walk_directory(const Path path, int depth) {
    DIR *dir = opendir(path);
    if (!dir) {
        return EXIT_FAILURE;
    }

    struct dirent *directory;
    while ((directory = readdir(dir)) != NULL) {
        if (!is_valid_file(directory) || is_hidden_file(directory)) {
            continue;
        }

        indent(depth);
    }

    closedir(dir);
}

int main(int argc, const char **argv) {
    char *target_dir = (char *)argv[1];

    if (argc < 2) {
        target_dir = ".";
    }

    int opt;
    while ((opt = getopt(argc, (char **)argv, "al")) != -1) {
        switch (opt) {
        case 'a':
            SET_ALL_FLAG;
            break;
        case 'l':
            SET_INFO_FLAG;
            break;
        case '?':
            return 1;
        }
    }

    int depth = 0;
    printf(".\n");
    walk_dir(target_dir, depth);
}
