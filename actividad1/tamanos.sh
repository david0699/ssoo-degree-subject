FILE_NAME="file_list.txt"
printf "\n== Running lista_size_mac.exe to list file sizes in ./test_files and save to %s ==\n" "$FILE_NAME"
if ! ./lista_size_mac.exe "$FILE_NAME" "./test_files"; then
    printf 'Failed to list file sizes.\n' >&2
    exit 1
fi
printf "\n== Getting directory size, max file size and min file size ==\n"
DIRECTORY_SIZE=$(du -sh ./test_files | cut -f1)
MAX_FILE=$(awk -F 'Size: | bytes' '$2 ~ /^[0-9]+$/ {print $2 "\t" $0}' "$FILE_NAME" | sort -nr | head -1 | cut -f2-)
MIN_FILE=$(awk -F 'Size: | bytes' '$2 ~ /^[0-9]+$/ {print $2 "\t" $0}' "$FILE_NAME" | sort -n | head -1 | cut -f2-)
printf "Directory size: %s\n" "$DIRECTORY_SIZE"
printf "Largest %s\n" "$MAX_FILE"
printf "Smallest %s\n" "$MIN_FILE"