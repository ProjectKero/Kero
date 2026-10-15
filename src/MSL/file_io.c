#include <MSL/ansi_files.h>
#include <stdio.h>
#include <stdlib.h>

int fflush(FILE* file);

/**
 * @note Match: 100%
 */
int fclose(FILE* file)
{
    int flush_result, close_result;

    if (file == 0)
        return (-1);
    if (file->mode.file_kind == __closed_file)
        return (0);

    flush_result = fflush(file);

    close_result = (*file->close_proc)(file->handle);

    file->mode.file_kind = __closed_file;
    file->handle = 0;

    if (file->state.free_buffer)
        free((FILE*) file->buffer);
    return ((flush_result || close_result) ? -1 : 0);
}

/**
 * @note Match: 100%
 */
int fflush(FILE* file)
{
    unsigned long pos;

    if (file == 0) {
        return __flush_all();
    }

    if (file->state.error != 0 || file->mode.file_kind == __closed_file) {
        return -1;
    }

    if (file->mode.io_mode == __read) {
        return 0;
    }

    if (file->state.io_state >= __rereading) {
        file->state.io_state = __reading;
    }

    if (file->state.io_state == __reading) {
        file->buffer_len = 0;
    }

    if (file->state.io_state != __writing) {
        file->state.io_state = __neutral;
        return 0;
    }

    if (file->mode.file_kind != __disk_file) {
        pos = 0;
    } else {
        pos = ftell(file);
    }

    if (__flush_buffer(file, 0) != 0) {
        file->state.error = 1;
        file->buffer_len = 0;
        return -1;
    }

    file->state.io_state = __neutral;
    file->position = pos;
    file->buffer_len = 0;
    return 0;
}
