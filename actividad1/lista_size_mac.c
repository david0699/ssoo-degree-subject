// Import libraries
#include <stdio.h>
#include <dirent.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>

// Def main
int main(int argc, char *argv[]) {

    char *out_file_name = "lista_size.txt";
    char *dir_path = "."; // Current directory
    if (argc == 2) {
        out_file_name = argv[1];
    }
    // read current folder
    DIR *dir = opendir(dir_path);
    if (dir == NULL) {
        printf("Error opening directory\n");
        exit(EXIT_FAILURE);
    }
    struct dirent *entry;

    FILE *fptr = fopen(out_file_name, "w");
    if (fptr == NULL) {
        printf("Error opening file\n");
        exit(EXIT_FAILURE);
    }
    
    // Print each file with its size
    while ((entry = readdir(dir)) != NULL) {
        struct stat file_stat;
        
        if (entry->d_type != DT_REG || strcmp(entry->d_name, out_file_name) == 0) {
            continue; // Skip non-regular files or the output file itself
        }

        if (stat(entry->d_name, &file_stat) == 0) {
            printf("File: %s, Size: %ld bytes\n", entry->d_name, (long)file_stat.st_size);
            fprintf(fptr, "File: %s, Size: %ld bytes\n", entry->d_name, (long)file_stat.st_size);
        } else {
            printf("File: %s, Size: Error\n", entry->d_name);
            printf("Error getting size for file: %s\n", entry->d_name);
            fprintf(fptr, "File: %s, Size: Error\n", entry->d_name);
        }
    }
    //Close the directory and file
    closedir(dir);
    fclose(fptr);
    // Exit the program
    exit(EXIT_SUCCESS);
}
