#include <MSL/ansi_files.h>
#include <MSL/uart_console_io.h>
#include <stdlib.h>
#include <stdio.h>
#include "PowerPC_EABI_Support/MetroTRK/trk.h"

char stdin_buff[0x100];
char stdout_buff[0x100];
char stderr_buff[0x100];

/* The console read/close procs are MetroTRK's 4-argument versions. */
files __files = {
    {
        0,
        0, 1, 1, 2, 0, 0,
        0, 0, 0, 0,
        0, 0, 0,
        { 0, 0 },
        { 0, 0 },
        0,
        (unsigned char*) &stdin_buff,
        0x100,
        (unsigned char*) &stdin_buff,
        0, 0, 0, 0,
        NULL,
        (__io_proc) __read_console,
        __write_console,
        (__close_proc) __close_console,
        NULL,
        &__files._stdout,
    },
    {
        1,
        0, 2, 1, 2, 0, 0,
        0, 0, 0, 0,
        0, 0, 0,
        { 0, 0 },
        { 0, 0 },
        0,
        (unsigned char*) &stdout_buff,
        0x100,
        (unsigned char*) &stdout_buff,
        0, 0, 0, 0,
        NULL,
        (__io_proc) __read_console,
        __write_console,
        (__close_proc) __close_console,
        NULL,
        &__files._stderr,
    },
    {
        2,
        0, 2, 0, 2, 0, 0,
        0, 0, 0, 0,
        0, 0, 0,
        { 0, 0 },
        { 0, 0 },
        0,
        (unsigned char*) &stderr_buff,
        0x100,
        (unsigned char*) &stderr_buff,
        0, 0, 0, 0,
        NULL,
        (__io_proc) __read_console,
        __write_console,
        (__close_proc) __close_console,
        NULL,
        &__files.empty,
    },
};

/**
 * @note Match: 100%
 */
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

/**
 * @note Match: 100%
 */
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
