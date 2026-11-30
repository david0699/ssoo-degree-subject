FILE_NAME="file_list.txt"
printf "\n== Running script lista_size.exe to list file sizes in the current directory and save to %s ==\n" "$FILE_NAME"
if ! ./lista_size_mac.exe "$FILE_NAME"; then
    printf 'Failed to list file sizes.\n' >&2
    exit 1
fi
printf "\n== Getting directory size, max file size and min file size ==\n"
DIRECTORY_SIZE=$(du -sh ./test_files | cut -f1)
MAX_FILE_SIZE=$(awk -F 'Size: | bytes' '$2 ~ /^[0-9]+$/ {print $2}' "$FILE_NAME" | sort -nr | head -1)
MIN_FILE_SIZE=$(awk -F 'Size: | bytes' '$2 ~ /^[0-9]+$/ {print $2}' "$FILE_NAME" | sort -n | head -1)
printf "Directory size: %s\n" "$DIRECTORY_SIZE"
printf "Max file size: %s bytes\n" "$MAX_FILE_SIZE"
printf "Min file size: %s bytes\n" "$MIN_FILE_SIZE"
