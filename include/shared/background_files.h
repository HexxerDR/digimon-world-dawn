/* What a palette, character or screen file holds when it is unpacked, and the files of one background. */
#ifndef SHARED_BACKGROUND_FILES_H
#define SHARED_BACKGROUND_FILES_H
#include "types.h"

/* ---- types ---- */

typedef struct PaletteData {
    u8 pad0[0xc];
    void *data;             /* 0x0c */
} PaletteData;

typedef struct CharacterData {
    u8 pad0[0x10];
    u32 size;               /* 0x10: bytes */
    void *data;             /* 0x14 */
} CharacterData;

typedef struct ScreenData {
    u8 pad0[0xc];
    u16 data[1];            /* 0x0c: the tiles start here */
} ScreenData;

/* A background: its three files and the parts in them that are used */
typedef struct BgGraphics {
    void *paletteFile;
    void *charFile;
    void *screenFile;
    PaletteData *palette;   /* 0x0c */
    CharacterData *chars;   /* 0x10 */
    ScreenData *screen;     /* 0x14 */
} BgGraphics;

#endif
