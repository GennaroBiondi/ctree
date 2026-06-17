#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

int flags = 0;

#define SET_ALL_FLAG flags |= 1 << 0
#define SET_INFO_FLAG flags |= 1 << 1
#define GET_ALL_FLAG flags & (1 << 0)
#define GET_INFO_FLAG flags & (1 << 1)

void indent(const int n) { printf("%*s", n, ""); }

int is_valid_file(struct dirent *entry) {
    return strcmp(entry->d_name, ".") != 0 && strcmp(entry->d_name, "..") != 0;
}

int is_hidden_file(struct dirent *entry) { return entry->d_name[0] == '.'; }

DIR *get_dir(const char *path) {
    DIR *dir = opendir(path);
    if (!dir)
        return NULL;

    return dir;
}

int is_dir(struct dirent *entry, const char *path, char *child,
           size_t buf_size) {
    if (entry->d_type == DT_UNKNOWN) {
        // We need the stat call

        snprintf(child, buf_size, "%s/%s", path, entry->d_name);

        struct stat st;
        return stat(child, &st) == 0 && S_ISDIR(st.st_mode);
    } else {
        return entry->d_type == DT_DIR;
    }
}

int walk_dir(const char *path, int depth) {
    DIR *dir = get_dir(path);

    if (dir == NULL) {
        return 1;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (!is_valid_file(entry))
            continue;
        if (is_hidden_file(entry) && ~GET_ALL_FLAG)
            continue;

        indent(depth);
        // if (GET_INFO_FLAG) {
        //     printf("├ %s\t\t%zu\n", entry->d_name, st.st_size);
        // } else {
        printf("├ %s\n", entry->d_name);
        // }

        char child[1024];
        if (is_dir(entry, path, child, 1024)) {
            closedir(dir);
            walk_dir(child, depth + 2);
        }
    }
    closedir(dir);
    return 0;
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
