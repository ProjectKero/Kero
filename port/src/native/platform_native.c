/* The native side of the port: what port.h's platform functions do in a
 * desktop build. Options come from the environment (KERO_ATTRACT=5 for
 * ?attract=5), the disc from KERO_DISC: a GKREB2 disc image, or a folder
 * holding the disc's files. Audio goes to SDL. */
#ifndef _WIN32
#define _XOPEN_SOURCE 700 /* ucontext on macOS */
#define _DEFAULT_SOURCE
#endif

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <dirent.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <ucontext.h>
#endif

#include "../port.h"

double PortNowMs(void) { return (double) SDL_GetTicksNS() / 1000000.0; }

void PortSleepUntil(double dueMs) {
    double now = PortNowMs();

    if (dueMs > now) {
        SDL_DelayPrecise((Uint64) ((dueMs - now) * 1000000.0));
    }
}

void PortLogLine(const char *line) {
    fprintf(stdout, "%s\n", line);
    fflush(stdout);
}

/* The environment variable for option `name`: KERO_ and the name in capitals. */
static const char *Option(const char *name) {
    char key[64] = "KERO_";
    size_t i;

    for (i = 0; name[i] != '\0' && i + 6 < sizeof(key); i++) {
        key[5 + i] = (char) toupper((unsigned char) name[i]);
    }
    key[5 + i] = '\0';
    return getenv(key);
}

double PortQueryNumber(const char *name, double fallback) {
    const char *value = Option(name);
    char *end;
    double number;

    if (value == NULL) {
        return fallback;
    }
    number = strtod(value, &end);
    return end == value ? 1 : number;
}

s32 PortAutopressButtons(void) {
    static const struct {
        const char *name;
        s32 bit;
    } kButtons[] = {{"A", 0x100}, {"B", 0x200}, {"X", 0x400}, {"Y", 0x800}, {"START", 0x1000}};
    const char *want = Option("autopress");
    s32 mask = 0;

    while (want != NULL && *want != '\0') {
        size_t length = strcspn(want, ",");
        size_t i;

        for (i = 0; i < sizeof(kButtons) / sizeof(kButtons[0]); i++) {
            if (strlen(kButtons[i].name) == length && SDL_strncasecmp(want, kButtons[i].name, length) == 0) {
                mask |= kButtons[i].bit;
            }
        }
        want += length;
        if (*want == ',') {
            want++;
        }
    }
    return mask;
}

/* --- The disc. Every file has an offset in the image: its real one in a
 * disc image, or one made up in a folder of files (each file after the one
 * before it), so DVDFileInfo's startAddr works the same either way. */

typedef struct DiscFile {
    char *path;
    u32 offset;
    u32 length;
    char *hostPath; /* a folder's file; NULL in an image */
} DiscFile;

static DiscFile *sFiles;
static s32 sFileCount;
static s32 sFileCapacity;
static FILE *sImage;

static void AddFile(const char *path, u32 offset, u32 length, const char *hostPath) {
    DiscFile *file;

    if (sFileCount == sFileCapacity) {
        sFileCapacity = sFileCapacity != 0 ? sFileCapacity * 2 : 512;
        sFiles = realloc(sFiles, (size_t) sFileCapacity * sizeof(*sFiles));
    }
    file = &sFiles[sFileCount++];
    file->path = SDL_strdup(path);
    file->offset = offset;
    file->length = length;
    file->hostPath = hostPath != NULL ? SDL_strdup(hostPath) : NULL;
}

static u32 ReadBE32(const u8 *p) { return ((u32) p[0] << 24) | ((u32) p[1] << 16) | ((u32) p[2] << 8) | p[3]; }

/* Lists a GameCube disc image's files from its file system table. */
static BOOL OpenImage(const char *imagePath) {
    u8 header[0x430];
    u8 *fst;
    u32 fstOffset;
    u32 fstSize;
    u32 count;
    const char *names;
    /* The directories being walked: where each ends, and its path. */
    u32 dirEnd[16];
    char dirPath[16][256];
    s32 depth = 0;
    u32 i;

    sImage = fopen(imagePath, "rb");
    if (sImage == NULL || fread(header, sizeof(header), 1, sImage) != 1 || memcmp(header, "GKREB2", 6) != 0) {
        return FALSE;
    }
    fstOffset = ReadBE32(&header[0x424]);
    fstSize = ReadBE32(&header[0x428]);
    fst = malloc(fstSize);
    if (fseek(sImage, (long) fstOffset, SEEK_SET) != 0 || fread(fst, fstSize, 1, sImage) != 1) {
        free(fst);
        return FALSE;
    }
    count = ReadBE32(&fst[8]);
    names = (const char *) &fst[count * 12];
    dirEnd[0] = count;
    dirPath[0][0] = '\0';
    for (i = 1; i < count; i++) {
        const u8 *entry = &fst[i * 12];
        const char *name = names + (ReadBE32(entry) & 0xFFFFFF);
        char path[256];

        while (depth > 0 && i >= dirEnd[depth]) {
            depth--;
        }
        snprintf(path, sizeof(path), "%s%s", dirPath[depth], name);
        if (entry[0] != 0) {
            if (depth + 1 < 16) {
                depth++;
                dirEnd[depth] = ReadBE32(&entry[8]);
                snprintf(dirPath[depth], sizeof(dirPath[depth]), "%s/", path);
            }
        } else {
            AddFile(path, ReadBE32(&entry[4]), ReadBE32(&entry[8]), NULL);
        }
    }
    free(fst);
    return TRUE;
}

static u32 sFolderEnd;

/* Lists the files under `hostDir`, as disc paths under `discDir`. */
static void ScanFolder(const char *hostDir, const char *discDir) {
#ifdef _WIN32
    char pattern[1024];
    WIN32_FIND_DATAA found;
    HANDLE find;

    snprintf(pattern, sizeof(pattern), "%s\\*", hostDir);
    find = FindFirstFileA(pattern, &found);
    if (find == INVALID_HANDLE_VALUE) {
        return;
    }
    do {
        char host[1024];
        char disc[256];

        if (found.cFileName[0] == '.') {
            continue;
        }
        snprintf(host, sizeof(host), "%s\\%s", hostDir, found.cFileName);
        snprintf(disc, sizeof(disc), "%s%s", discDir, found.cFileName);
        if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            strncat(disc, "/", sizeof(disc) - strlen(disc) - 1);
            ScanFolder(host, disc);
        } else {
            AddFile(disc, sFolderEnd, found.nFileSizeLow, host);
            sFolderEnd += (found.nFileSizeLow + 0x7FFF) & ~0x7FFFu;
        }
    } while (FindNextFileA(find, &found));
    FindClose(find);
#else
    DIR *dir = opendir(hostDir);
    struct dirent *entry;

    if (dir == NULL) {
        return;
    }
    while ((entry = readdir(dir)) != NULL) {
        char host[1024];
        char disc[256];
        struct stat info;

        if (entry->d_name[0] == '.') {
            continue;
        }
        snprintf(host, sizeof(host), "%s/%s", hostDir, entry->d_name);
        snprintf(disc, sizeof(disc), "%s%s", discDir, entry->d_name);
        if (stat(host, &info) != 0) {
            continue;
        }
        if (S_ISDIR(info.st_mode)) {
            strncat(disc, "/", sizeof(disc) - strlen(disc) - 1);
            ScanFolder(host, disc);
        } else {
            AddFile(disc, sFolderEnd, (u32) info.st_size, host);
            sFolderEnd += ((u32) info.st_size + 0x7FFF) & ~0x7FFFu;
        }
    }
    closedir(dir);
#endif
}

static void OpenDisc(void) {
    static BOOL sOpened;
    const char *disc = getenv("KERO_DISC");

    if (sOpened) {
        return;
    }
    sOpened = TRUE;
    if (disc == NULL) {
        PortLog("set KERO_DISC to a GKREB2 disc image or a folder of its files");
        return;
    }
    if (OpenImage(disc)) {
        PortLog("disc image %s: %d files", disc, (int) sFileCount);
        return;
    }
    if (sImage != NULL) {
        fclose(sImage);
        sImage = NULL;
    }
    ScanFolder(disc, "");
    PortLog("disc folder %s: %d files", disc, (int) sFileCount);
}

s32 PortDiscFind(const char *path, u32 *offset) {
    s32 i;

    OpenDisc();
    for (i = 0; i < sFileCount; i++) {
        if (SDL_strcasecmp(sFiles[i].path, path) == 0) {
            *offset = sFiles[i].offset;
            return (s32) sFiles[i].length;
        }
    }
    return -1;
}

s32 PortDiscRead(void *addr, s32 length, u32 offset) {
    s32 i;

    if (sImage != NULL) {
        if (fseek(sImage, (long) offset, SEEK_SET) != 0) {
            return -1;
        }
        return (s32) fread(addr, 1, (size_t) length, sImage);
    }
    for (i = 0; i < sFileCount; i++) {
        const DiscFile *file = &sFiles[i];

        if (offset >= file->offset && offset - file->offset < file->length) {
            FILE *host = fopen(file->hostPath, "rb");
            s32 read;

            if (host == NULL || fseek(host, (long) (offset - file->offset), SEEK_SET) != 0) {
                if (host != NULL) {
                    fclose(host);
                }
                return -1;
            }
            read = (s32) fread(addr, 1, (size_t) length, host);
            fclose(host);
            return read;
        }
    }
    return -1;
}

/* --- Audio: one SDL stream each for the DSP's output and disc music. A
 * chunk that would queue more than 0.2s (the game running faster than real
 * time) is dropped. */

static SDL_AudioStream *sStreams[2];
static s32 sStreamRates[2];

void PortAudioSubmit(s32 stream, const s16 *frames, s32 count, s32 rate) {
    s16 swapped[2048 * 2];
    s32 i;

    if (sStreams[stream] == NULL || sStreamRates[stream] != rate) {
        SDL_AudioSpec spec = {SDL_AUDIO_S16, 2, rate};

        if (sStreams[stream] != NULL) {
            SDL_DestroyAudioStream(sStreams[stream]);
        } else if (!SDL_WasInit(SDL_INIT_AUDIO) && !SDL_InitSubSystem(SDL_INIT_AUDIO)) {
            return;
        }
        sStreams[stream] = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);
        sStreamRates[stream] = rate;
        if (sStreams[stream] == NULL) {
            return;
        }
        SDL_ResumeAudioStreamDevice(sStreams[stream]);
    }
    if (SDL_GetAudioStreamQueued(sStreams[stream]) > rate * 4 / 5 || count > 2048) {
        return;
    }
    for (i = 0; i < count; i++) {
        swapped[2 * i] = frames[2 * i + 1];
        swapped[2 * i + 1] = frames[2 * i];
    }
    SDL_PutAudioStreamData(sStreams[stream], swapped, count * 4);
}

/* --- Fibers. */

#define PORT_STACK_SIZE (512 * 1024)

#ifdef _WIN32

struct PortFiber {
    void *handle;
    PortFiberEntry entry;
    void *arg;
};

static void CALLBACK FiberStart(void *param) {
    PortFiber *fiber = param;

    fiber->entry(fiber->arg);
}

PortFiber *PortFiberFromCurrent(void) {
    static PortFiber sMain;

    sMain.handle = ConvertThreadToFiber(NULL);
    return &sMain;
}

PortFiber *PortFiberCreate(PortFiberEntry entry, void *arg) {
    PortFiber *fiber = calloc(1, sizeof(*fiber));

    PortFiberReset(fiber, entry, arg);
    return fiber;
}

void PortFiberReset(PortFiber *fiber, PortFiberEntry entry, void *arg) {
    /* A fiber can't be restarted in place; its old one has finished
     * (OSExitThread never returns into it), so it can go. */
    if (fiber->handle != NULL) {
        DeleteFiber(fiber->handle);
    }
    fiber->entry = entry;
    fiber->arg = arg;
    fiber->handle = CreateFiber(PORT_STACK_SIZE, FiberStart, fiber);
}

void PortFiberSwap(PortFiber *from, PortFiber *to) {
    (void) from;
    SwitchToFiber(to->handle);
}

#else

struct PortFiber {
    ucontext_t context;
    void *stack;
    PortFiberEntry entry;
    void *arg;
};

/* makecontext passes only ints, so a starting fiber finds itself here. */
static PortFiber *sStarting;

static void FiberStart(void) {
    PortFiber *fiber = sStarting;

    fiber->entry(fiber->arg);
}

PortFiber *PortFiberFromCurrent(void) {
    static PortFiber sMain;

    return &sMain;
}

PortFiber *PortFiberCreate(PortFiberEntry entry, void *arg) {
    PortFiber *fiber = calloc(1, sizeof(*fiber));

    fiber->stack = mmap(NULL, PORT_STACK_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
    PortFiberReset(fiber, entry, arg);
    return fiber;
}

void PortFiberReset(PortFiber *fiber, PortFiberEntry entry, void *arg) {
    getcontext(&fiber->context);
    fiber->context.uc_stack.ss_sp = fiber->stack;
    fiber->context.uc_stack.ss_size = PORT_STACK_SIZE;
    fiber->context.uc_link = NULL;
    fiber->entry = entry;
    fiber->arg = arg;
    makecontext(&fiber->context, FiberStart, 0);
}

void PortFiberSwap(PortFiber *from, PortFiber *to) {
    sStarting = to;
    swapcontext(&from->context, &to->context);
}

#endif
