#include <MSL/ansi_files.h>
#include <MSL/errno.h>

int _fseek(FILE* file, unsigned long offset, int whence);
long ftell(FILE* stream);

/**
 * @note Match: 100%
 */
long ftell(FILE* stream)
{
    int charsInUndoBuffer = 0;
    int position;

    unsigned char tmp_kind = stream->mode.file_kind;
    if (!(tmp_kind == __disk_file || tmp_kind == __console_file) || stream->state.error) {
        errno = EFPOS;
        return -1;
    }

    if (stream->state.io_state == __neutral)
        return (stream->position);

    position = stream->buffer_pos + (stream->buffer_ptr - stream->buffer);

    if (stream->state.io_state >= __rereading) {
        charsInUndoBuffer = stream->state.io_state - __rereading + 1;
        position -= charsInUndoBuffer;
    }

    return (position);
}

/**
 * @note Match: 100%
 */
int _fseek(FILE* file, unsigned long offset, int whence)
{
    if (file->mode.file_kind != 1 || file->state.error != 0) {
        errno = EFPOS;
        return -1;
    }

    if (file->state.io_state == 1) {
        if (__flush_buffer(file, 0) != 0) {
            file->state.error = 1;
            file->buffer_len = 0;
            errno = EFPOS;
            return -1;
        }
    }

    if (whence == SEEK_CUR) {
        whence = SEEK_SET;
        offset += ftell(file);
    }

    if ((whence != SEEK_END) && (file->mode.io_mode != 3) &&
        (file->state.io_state == 2 || file->state.io_state == 3)) {
        if ((offset >= file->position) || !(offset >= file->buffer_pos)) {
            file->state.io_state = 0;
        } else {
            file->buffer_ptr = file->buffer + (offset - file->buffer_pos);
            file->buffer_len = file->position - offset;
            file->state.io_state = 2;
        }
    } else {
        file->state.io_state = 0;
    }

    if (file->state.io_state == 0) {
        if (file->position_proc != 0 &&
            (int) file->position_proc(file->handle, &offset, whence, file->idle_proc)) {
            file->state.error = 1;
            file->buffer_len = 0;
            errno = EFPOS;
            return -1;
        } else {
            file->state.eof = 0;
            file->position = offset;
            file->buffer_len = 0;
        }
    }

    return 0;
}

/**
 * @note Match: 100%
 */
int fseek(FILE* stream, unsigned long offset, int whence)
{
    int code;
    code = _fseek(stream, offset, whence);
    return code;
}
