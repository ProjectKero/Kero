#include <MSL/ansi_files.h>

/**
 * @note Match: 100%
 */
int fwide(FILE* file, int mode)
{
    if (file == 0 || file->mode.file_kind == __closed_file) {
        return 0;
    }

    switch (file->mode.file_orientation) {
    case UNORIENTED:
        if (mode > 0) {
            file->mode.file_orientation = WIDE_ORIENTED;
        } else if (mode < 0) {
            file->mode.file_orientation = CHAR_ORIENTED;
        }
        return mode;
    case WIDE_ORIENTED:
        return 1;
    case CHAR_ORIENTED:
        return -1;
    }
}
