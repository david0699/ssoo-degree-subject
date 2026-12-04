FILE_NAME="/tmp/lista_sz"
DIRECTORY_TO_LIST="./test_files"
printf "\n== Running lista_size_mac.exe to list file sizes in %s and save to %s ==\n" "$DIRECTORY_TO_LIST" "$FILE_NAME"
if ! ./lista_size_mac.exe "$FILE_NAME" "$DIRECTORY_TO_LIST"; then
    printf 'Failed to list file sizes.\n' >&2
    exit 1
fi
printf "\n== Getting directory size, max file size and min file size ==\n"
DIRECTORY_SIZE=$(du -sh "$DIRECTORY_TO_LIST" | cut -f1)
MAX_FILE=$(awk -F 'Size: | bytes' '$2 ~ /^[0-9]+$/ {print $2 "\t" $0}' "$FILE_NAME" | sort -nr | head -1 | cut -f2-)
MIN_FILE=$(awk -F 'Size: | bytes' '$2 ~ /^[0-9]+$/ {print $2 "\t" $0}' "$FILE_NAME" | sort -n | head -1 | cut -f2-)
printf "Directory size: %s\n" "$DIRECTORY_SIZE"
printf "Largest %s\n" "$MAX_FILE"
printf "Smallest %s\n" "$MIN_FILE"
