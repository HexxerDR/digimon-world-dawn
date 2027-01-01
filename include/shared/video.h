/* The two requests that the video functions of display.c take. Some source files keep a type of their own for one of them, with
 * other types of the fields: their machine code needs it, so this header stands apart from graphics.h. */
#ifndef SHARED_VIDEO_H
#define SHARED_VIDEO_H
#include "types.h"

/* ---- types ---- */

/* Parameter of Video_QueueCopy */
typedef struct VramRequest {
    u16 flags;              /* 0x00: VRAM_COPY_... */
    void *src;              /* 0x04 */
    void *dst;              /* 0x08 */
    s16 dstTile;            /* 0x0c: VRAM_COPY_ROWS: first tile in dst */
    u16 unusedE;            /* read by nothing */
    u16 rowSize;            /* 0x10: VRAM_COPY_ROWS: bytes per row */
    u16 rows;               /* 0x12 */
    u16 size;               /* 0x14: bytes, without VRAM_COPY_ROWS */
} VramRequest;

/* Parameter of Background_CopyScreenMain and Background_CopyScreenSub: a part of a map of tiles. Places and sizes in tiles */
typedef struct ScreenCopy {
    u8 bg;                  /* 0x00 */
    s16 firstTile;          /* 0x02: is added to every tile number */
    s16 palette;            /* 0x04: the same for the palette numbers */
    s16 x;                  /* 0x06 */
    s16 y;                  /* 0x08 */
    s16 srcX;               /* 0x0a */
    s16 srcY;               /* 0x0c */
    s16 width;              /* 0x0e */
    s16 height;             /* 0x10 */
    u16 *src;               /* 0x14: 0 = firstTile everywhere */
    s16 srcWidth;           /* 0x18 */
    s16 srcHeight;          /* 0x1a */
} ScreenCopy;

#endif
