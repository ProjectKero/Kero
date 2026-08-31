#include <MSL/ansi_files.h>
#include <stdlib.h>
#include <stdio.h>

unsigned int __flush_all(void)
{
    unsigned int ret = 0;
    FILE* file = &__files._stdin;

    while (file) {
        if (file->mode.file_kind != __closed_file && fflush(file)) {
            ret = -1;
        }
        file = file->next_file;
    }

    return ret;
}

void __close_all(void)
{
    FILE* file = &__files._stdin;
    FILE* last_file;

    while (file != 0) {
        if (file->mode.file_kind != __closed_file) {
            fclose(file);
        }

        last_file = file;
        file = file->next_file;

        if (last_file->is_dynamically_allocated) {
            free(last_file);
        } else {
            last_file->mode.file_kind = __unavailable_file;
            if (file != 0 && file->is_dynamically_allocated) {
                last_file->next_file = 0;
            }
        }
    }
}
