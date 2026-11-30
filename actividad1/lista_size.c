#include <windows.h>
#include <stdio.h>
#include <string.h>

char *get_file_name_from_args(int argc, char *argv[]) {
    if (argc == 2) {
        return argv[1];
    }
    return "lista_size.txt";
}

int read_directory_and_write_sizes(FILE *fptr) {
    WIN32_FIND_DATA entry;
    HANDLE search = FindFirstFile("test_files\\*", &entry);

    if (search == INVALID_HANDLE_VALUE) {
        fprintf(stderr, "Error opening directory. Windows error: %lu\n",
                (unsigned long)GetLastError());
        return 1;
    }

    do {
        // Omitir directorios y enlaces u otros puntos de análisis.
        if (entry.dwFileAttributes &
            (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) {
            continue;
        }

        // Combinar las dos partes del tamaño en un entero de 64 bits.
        unsigned long long size =
            ((unsigned long long)entry.nFileSizeHigh << 32) |
            entry.nFileSizeLow;

        printf("File: %s, Size: %llu bytes\n",
               entry.cFileName, size);

        if (fprintf(fptr, "File: %s, Size: %llu bytes\n",
                    entry.cFileName, size) < 0) {
            perror("Error writing output file");
            FindClose(search);
            return 1;
        }
    } while (FindNextFile(search, &entry));

    DWORD error = GetLastError();

    FindClose(search);

    if (error != ERROR_NO_MORE_FILES) {
        fprintf(stderr, "Error reading directory. Windows error: %lu\n",
                (unsigned long)error);
        return 1;
    }

    return 0;
}

int main(int argc, char *argv[]) {
    char *out_file_name = get_file_name_from_args(argc, argv);
    FILE *fptr = fopen(out_file_name, "w");
    if (fptr == NULL) {
        fprintf(stderr, "Error opening file\n");
        return 1;
    }
    int result = read_directory_and_write_sizes(fptr);
    if (fclose(fptr) == EOF) {
        perror("Error closing output file");
        return 1;
    }
    return result;
}
