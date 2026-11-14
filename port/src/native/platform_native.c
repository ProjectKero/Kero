/* The native side of the port: what port.h's platform functions do in a
 * desktop build. Options come from the environment (KERO_ATTRACT=5), the
 * disc from the command line, KERO_DISC or the player's
 * choice. Audio goes to SDL. */
#ifndef _WIN32
#define _XOPEN_SOURCE 700 /* ucontext on macOS */
#define _DEFAULT_SOURCE
#endif

#include <ctype.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL.h>
#include <nod.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/mman.h>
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
    static FILE *sLog;
    static BOOL sLogOpened;

    fprintf(stdout, "%s\n", line);
    fflush(stdout);
    /* A double-clicked program has no console to read: keep a copy. */
    if (!sLogOpened) {
        const char *dir = SDL_GetBasePath();
        char path[1024];

        sLogOpened = TRUE;
        if (dir != NULL) {
            SDL_snprintf(path, sizeof(path), "%skero.log", dir);
            sLog = fopen(path, "w");
        }
    }
    if (sLog != NULL) {
        fprintf(sLog, "%s\n", line);
        fflush(sLog);
    }
}

void PortChooseWindow(s32 *x, s32 *y, u32 *width, u32 *height) {
    SDL_DisplayID display;
    SDL_Rect usable;
    s32 w = 1280;
    s32 h = 960;

    *x = -1; /* let the system place it */
    *y = -1;
    *width = (u32) w;
    *height = (u32) h;
    if (!SDL_InitSubSystem(SDL_INIT_VIDEO)) {
        return;
    }
    display = SDL_GetPrimaryDisplay();
    if (display != 0 && SDL_GetDisplayUsableBounds(display, &usable)) {
        /* Leave room for the title bar and frame, which the size leaves out. */
        if (h > usable.h * 85 / 100) {
            h = usable.h * 85 / 100;
            w = h * 4 / 3;
        }
        if (w > usable.w * 95 / 100) {
            w = usable.w * 95 / 100;
            h = w * 3 / 4;
        }
        *width = (u32) w;
        *height = (u32) h;
        *x = usable.x + (usable.w - w) / 2;
        *y = usable.y + (usable.h - h) / 2;
    }
    SDL_QuitSubSystem(SDL_INIT_VIDEO);
}

static bool SDLCALL FullscreenKeys(void *userdata, SDL_Event *event) {
    SDL_Window *window;

    (void) userdata;
    if (event->type != SDL_EVENT_KEY_DOWN || event->key.repeat) {
        return true;
    }
    if (event->key.key == SDLK_F11 || (event->key.key == SDLK_RETURN && (event->key.mod & SDL_KMOD_ALT))) {
        window = SDL_GetWindowFromID(event->key.windowID);
        if (window != NULL) {
            SDL_SetWindowFullscreen(window, (SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) == 0);
        }
    }
    return true;
}

void PortWatchFullscreenKeys(void) { SDL_AddEventWatch(FullscreenKeys, NULL); }

void PortShowError(const char *message) {
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Kero", message, NULL);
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

/* --- The disc: the player's own GKREB2 image, in any format nod reads
 * (.iso/.gcm, Dolphin's .rvz, .wia, .gcz, .ciso, NFS). Its path comes from
 * the command line or KERO_DISC, else the one remembered from last time,
 * else the player picks it. A GameCube disc is one partition laid out like
 * the disc itself, so a file's offset there is its offset on the disc. */

#define KERO_GAME_ID "GKREB2"

typedef struct DiscFile {
    char *path;
    u32 offset;
    u32 length;
} DiscFile;

static DiscFile *sFiles;
static s32 sFileCount;
static s32 sFileCapacity;
static NodHandle *sDisc;
static NodHandle *sPartition;
static char *sDiscPath; /* from the command line */

static void AddFile(const char *path, u32 offset, u32 length) {
    DiscFile *file;

    if (sFileCount == sFileCapacity) {
        sFileCapacity = sFileCapacity != 0 ? sFileCapacity * 2 : 512;
        sFiles = SDL_realloc(sFiles, (size_t) sFileCapacity * sizeof(*sFiles));
    }
    file = &sFiles[sFileCount++];
    file->path = SDL_strdup(path);
    file->offset = offset;
    file->length = length;
}

static u32 ReadBE32(const u8 *p) { return ((u32) p[0] << 24) | ((u32) p[1] << 16) | ((u32) p[2] << 8) | p[3]; }

static BOOL ReadPartition(void *addr, size_t length, u64 offset) {
    u8 *out = addr;

    if (nod_seek(sPartition, (int64_t) offset, 0) < 0) {
        return FALSE;
    }
    while (length > 0) {
        int64_t read = nod_read(sPartition, out, length);

        if (read <= 0) {
            return FALSE;
        }
        out += read;
        length -= (size_t) read;
    }
    return TRUE;
}

static void CloseDisc(void) {
    nod_free(sPartition);
    nod_free(sDisc);
    sPartition = NULL;
    sDisc = NULL;
    sFileCount = 0;
}

/* Opens the image at `path` and lists its files. On failure, says why in
 * `error`. */
static BOOL OpenImage(const char *path, char *error, size_t errorSize) {
    NodDiscHeader header;
    u8 boot[0x430];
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

    CloseDisc();
    if (nod_disc_open(path, NULL, &sDisc) != NOD_RESULT_OK) {
        snprintf(error, errorSize, "%s isn't a disc image Kero can read (%s).", path, nod_error_message());
        CloseDisc();
        return FALSE;
    }
    if (nod_disc_header(sDisc, &header) != NOD_RESULT_OK || memcmp(header.game_id, KERO_GAME_ID, 6) != 0) {
        snprintf(error, errorSize, "%s is %.6s, not Ribbit King (USA, %s).", path, header.game_id, KERO_GAME_ID);
        CloseDisc();
        return FALSE;
    }
    if (nod_disc_open_partition_kind(sDisc, NOD_PARTITION_KIND_DATA, NULL, &sPartition) != NOD_RESULT_OK ||
        !ReadPartition(boot, sizeof(boot), 0)) {
        snprintf(error, errorSize, "%s could not be read (%s).", path, nod_error_message());
        CloseDisc();
        return FALSE;
    }
    fstOffset = ReadBE32(&boot[0x424]);
    fstSize = ReadBE32(&boot[0x428]);
    fst = SDL_malloc(fstSize);
    if (!ReadPartition(fst, fstSize, fstOffset)) {
        snprintf(error, errorSize, "%s could not be read (%s).", path, nod_error_message());
        SDL_free(fst);
        CloseDisc();
        return FALSE;
    }
    count = ReadBE32(&fst[8]);
    names = (const char *) &fst[count * 12];
    dirEnd[0] = count;
    dirPath[0][0] = '\0';
    for (i = 1; i < count; i++) {
        const u8 *entry = &fst[i * 12];
        const char *name = names + (ReadBE32(entry) & 0xFFFFFF);
        char filePath[256];

        while (depth > 0 && i >= dirEnd[depth]) {
            depth--;
        }
        snprintf(filePath, sizeof(filePath), "%s%s", dirPath[depth], name);
        if (entry[0] != 0) {
            if (depth + 1 < 16) {
                depth++;
                dirEnd[depth] = ReadBE32(&entry[8]);
                snprintf(dirPath[depth], sizeof(dirPath[depth]), "%s/", filePath);
            }
        } else {
            AddFile(filePath, ReadBE32(&entry[4]), ReadBE32(&entry[8]));
        }
    }
    SDL_free(fst);
    return TRUE;
}

/* Where the path of the last disc that worked is kept. */
static char *RememberedDiscFile(void) {
    char *dir = SDL_GetPrefPath(NULL, "Kero");
    char *file = NULL;

    if (dir != NULL) {
        SDL_asprintf(&file, "%sdisc.txt", dir);
        SDL_free(dir);
    }
    return file;
}

static char *RememberedDisc(void) {
    char *file = RememberedDiscFile();
    char *path = file != NULL ? SDL_LoadFile(file, NULL) : NULL;

    SDL_free(file);
    if (path != NULL) {
        path[strcspn(path, "\r\n")] = '\0';
    }
    return path;
}

static void RememberDisc(const char *path) {
    char *file = RememberedDiscFile();

    if (file != NULL) {
        SDL_SaveFile(file, path, strlen(path));
        SDL_free(file);
    }
}

/* Opens `path` as the disc and, if it is the right one, remembers it. */
static BOOL TryDisc(const char *path, char *error, size_t errorSize) {
    char *full = SDL_strdup(path);

#ifndef _WIN32
    {
        char *resolved = realpath(path, NULL);

        if (resolved != NULL) {
            SDL_free(full);
            full = SDL_strdup(resolved);
            free(resolved);
        }
    }
#endif
    if (!OpenImage(full, error, errorSize)) {
        SDL_free(full);
        return FALSE;
    }
    RememberDisc(full);
    PortLog("disc %s: %d files", full, (int) sFileCount);
    SDL_free(full);
    return TRUE;
}

typedef struct DiscChoice {
    SDL_AtomicInt done;
    char *path;
} DiscChoice;

static void SDLCALL DiscChosen(void *userdata, const char *const *files, int filter) {
    DiscChoice *choice = userdata;

    (void) filter;
    if (files != NULL && files[0] != NULL) {
        choice->path = SDL_strdup(files[0]);
    }
    SDL_SetAtomicInt(&choice->done, 1);
}

/* Asks the player for their disc image; NULL if they cancel. */
static char *ChooseDisc(void) {
    static const SDL_DialogFileFilter kFilters[] = {
        {"GameCube disc images", "iso;gcm;rvz;wia;gcz;ciso;nfs"},
        {"All files", "*"},
    };
    DiscChoice choice = {{0}, NULL};

    SDL_ShowOpenFileDialog(DiscChosen, &choice, NULL, kFilters, 2, NULL, false);
    while (SDL_GetAtomicInt(&choice.done) == 0) {
        SDL_PumpEvents();
        SDL_Delay(10);
    }
    return choice.path;
}

void PortOpenDisc(void) {
    static BOOL sOpened;
    char error[1024] = "";
    const char *given = sDiscPath != NULL ? sDiscPath : getenv("KERO_DISC");
    char *path;

    if (sOpened) {
        return;
    }
    sOpened = TRUE;
    if (given != NULL) {
        if (TryDisc(given, error, sizeof(error))) {
            return;
        }
    } else {
        path = RememberedDisc();
        if (path != NULL && TryDisc(path, error, sizeof(error))) {
            SDL_free(path);
            return;
        }
        SDL_free(path);
        error[0] = '\0'; /* a disc that moved since last time: just ask again */
    }
    for (;;) {
        if (error[0] != '\0') {
            PortLog("%s", error);
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Kero", error, NULL);
        } else {
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Kero",
                                     "Choose your Ribbit King disc image (.iso or .rvz).", NULL);
        }
        path = ChooseDisc();
        if (path == NULL) {
            PortLog("no disc chosen");
            exit(1);
        }
        if (TryDisc(path, error, sizeof(error))) {
            SDL_free(path);
            return;
        }
        SDL_free(path);
    }
}

s32 PortPlatformArgs(int argc, char **argv) {
    char error[1024];

    if (argc == 3 && strcmp(argv[1], "--check-disc") == 0) {
        if (!TryDisc(argv[2], error, sizeof(error))) {
            fprintf(stderr, "%s\n", error);
            return 1;
        }
        CloseDisc();
        return 0;
    }
    if (argc >= 2 && argv[1][0] != '-') {
        sDiscPath = SDL_strdup(argv[1]);
    }
    return -1;
}

s32 PortDiscFind(const char *path, u32 *offset) {
    s32 i;

    PortOpenDisc();
    for (i = 0; i < sFileCount; i++) {
        if (SDL_strcasecmp(sFiles[i].path, path) == 0) {
            *offset = sFiles[i].offset;
            return (s32) sFiles[i].length;
        }
    }
    return -1;
}

s32 PortDiscRead(void *addr, s32 length, u32 offset) {
    if (sPartition == NULL || !ReadPartition(addr, (size_t) length, offset)) {
        return -1;
    }
    return length;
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

/* A fiber's stack. */
static void *AllocStack(void) {
    void *stack = mmap(NULL, PORT_STACK_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

    if (stack == MAP_FAILED) {
        PortLog("can't allocate a thread's stack");
        abort();
    }
    return stack;
}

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

    fiber->stack = AllocStack();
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
