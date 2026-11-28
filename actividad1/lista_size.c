#include <windows.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {
    char *out_file_name = "lista_size.txt";
    if (argc == 2) {
        out_file_name = argv[1];
    }

    FILE *fptr = fopen(out_file_name, "w");
    if (fptr == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    WIN32_FIND_DATA entry;
    HANDLE search = FindFirstFile("*", &entry);

    if (search == INVALID_HANDLE_VALUE) {
        fprintf(stderr, "Error opening directory. Windows error: %lu\n",
                (unsigned long)GetLastError());
        fclose(fptr);
        return 1;
    }

    while (FindNextFile(search, &entry)) {
        // Omitir directorios y enlaces u otros puntos de análisis.
        if (entry.dwFileAttributes &
            (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) {
            continue;
        }

        // Omitir el propio fichero de salida.
        if (_stricmp(entry.cFileName, out_file_name) == 0) {
            continue;
        }

        // Combinar las dos partes del tamaño en un entero de 64 bits.
        unsigned long long size =
            ((unsigned long long)entry.nFileSizeHigh << 32) |
            entry.nFileSizeLow;

        printf("File: %s, Size: %llu bytes\n",
               entry.cFileName, size);

        fprintf(fptr, "File: %s, Size: %llu bytes\n",
                entry.cFileName, size);
    }

    DWORD error = GetLastError();

    FindClose(search);
    fclose(fptr);

    if (error != ERROR_NO_MORE_FILES) {
        fprintf(stderr, "Error reading directory. Windows error: %lu\n",
                (unsigned long)error);
        return 1;
    }

    return 0;
}