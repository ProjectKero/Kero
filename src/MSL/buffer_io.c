#include <MSL/ansi_files.h>

void __prep_buffer(FILE* file);

/**
 * @note Match: 100%
 */
void __prep_buffer(FILE* file)
{
    file->buffer_ptr = file->buffer;
    file->buffer_len = file->buffer_size;
    file->buffer_len -= file->position & file->buffer_alignment;
    file->buffer_pos = file->position;
}

/**
 * @note Match: 100%
 */
int __flush_buffer(FILE* file, size_t* bytes_flushed)
{
    size_t len;
    int res;

    len = file->buffer_ptr - file->buffer;
    if (len != 0) {
        file->buffer_len = len;
        res = file->write_proc(file->handle, file->buffer, &file->buffer_len,
                               file->idle_proc);
        if (bytes_flushed != 0) {
            *bytes_flushed = file->buffer_len;
        }
        if (res != 0) {
            return res;
        }
        file->position += file->buffer_len;
    }

    file->buffer_ptr = file->buffer;
    file->buffer_len = file->buffer_size;
    file->buffer_len -= file->position & file->buffer_alignment;
    file->buffer_pos = file->position;
    return 0;
}
