#include <dirent.h>
#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

const char *get_arg_or_default(int argc, char *argv[],
                               int position, const char *default_value) {
    if (position >= 0 && position < argc) {
        return argv[position];
    }
    return default_value;
}

int read_directory_and_write_sizes(FILE *fptr, const char *out_file_name,
                                   const char *dir_path) {
    DIR *dir = opendir(dir_path);
    if (dir == NULL) {
        perror("Error opening directory");
        return 1;
    }

    int result = 0;
    struct dirent *entry;
    for (;;) {
        errno = 0;
        entry = readdir(dir);
        if (entry == NULL) {
            if (errno != 0) {
                perror("Error reading directory");
                result = 1;
            }
            break;
        }

        if (entry->d_type != DT_REG || strcmp(entry->d_name, out_file_name) == 0) {
            continue;
        }

        struct stat file_stat;
        if (fstatat(dirfd(dir), entry->d_name, &file_stat, 0) != 0) {
            perror(entry->d_name);
            result = 1;
            continue;
        }

        printf("File: %s, Size: %jd bytes\n", entry->d_name, (intmax_t)file_stat.st_size);
        if (fprintf(fptr, "File: %s, Size: %jd bytes\n",
                    entry->d_name, (intmax_t)file_stat.st_size) < 0) {
            perror("Error writing output file");
            result = 1;
            break;
        }
    }

    if (closedir(dir) != 0) {
        perror("Error closing directory");
        result = 1;
    }
    return result;
}

int main(int argc, char *argv[]) {
    const char *out_file_name = get_arg_or_default(argc, argv, 1, "lista_size.txt");
    const char *dir_path = get_arg_or_default(argc, argv, 2, "./");
    FILE *fptr = fopen(out_file_name, "w");
    if (fptr == NULL) {
        perror("Error opening output file");
        return 1;
    }

    int result = read_directory_and_write_sizes(fptr, out_file_name, dir_path);
    if (fclose(fptr) == EOF) {
        perror("Error closing output file");
        return 1;
    }
    return result;
}
