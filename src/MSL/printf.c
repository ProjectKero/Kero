#include <MSL/ansi_files.h>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

typedef struct {
    char* CharStr;
    unsigned long MaxCharCount;
    unsigned long CharsWritten;
} __OutStrCtrl;

extern int __pformatter(void* pWriteProc, void* pCtrl, const char* format, va_list arg);

static void* __StringWrite(void* pCtrl, const char* pBuffer, size_t char_num);
void* __FileWrite(void* pFile, const char* pBuffer, size_t char_num);

// NonMatching: one extra callee-saved register vs target (r25-r31 vs r26-r31);
// logic is correct and verified against real disassembly, register allocation
// pressure from this null-termination block doesn't collapse to match
int sprintf(const char* s, const char* format, ...)
{
    int end;
    __OutStrCtrl osc;
    va_list args;

    osc.CharStr = (char*) s;
    osc.MaxCharCount = 0x02000000;
    osc.CharsWritten = 0;

    va_start(args, format);
    end = __pformatter(&__StringWrite, &osc, format, args);

    if (s) {
        int idx = -2;
        if (end != -1) {
            idx = end;
        }
        ((char*) s)[idx] = 0;
    }

    return end;
}

int vprintf(const char* format, va_list arg)
{
    int ret;

    if (fwide(stdout, -1) >= 0) {
        return -1;
    }

    ret = __pformatter(&__FileWrite, (void*) stdout, format, arg);
    return ret;
}

int printf(const char* format, ...)
{
    int res;
    va_list args;

    if (fwide(stdout, -1) >= 0) {
        return -1;
    }

    va_start(args, format);
    res = __pformatter(&__FileWrite, (void*) stdout, format, args);

    return res;
}

static void* __StringWrite(void* pCtrl, const char* pBuffer, size_t char_num)
{
    size_t chars;
    __OutStrCtrl* ctrl = (__OutStrCtrl*) pCtrl;

    chars = ((ctrl->CharsWritten + char_num) <= ctrl->MaxCharCount) ? char_num
                                                                     : ctrl->MaxCharCount - ctrl->CharsWritten;
    memcpy(ctrl->CharStr + ctrl->CharsWritten, pBuffer, chars);
    ctrl->CharsWritten += chars;
    return (void*) 1;
}

void* __FileWrite(void* pFile, const char* pBuffer, size_t char_num)
{
    return (fwrite(pBuffer, 1, char_num, (FILE*) pFile) == char_num ? pFile : 0);
}
