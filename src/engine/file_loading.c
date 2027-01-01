/* arm9 0x02081D00-0x020820F0, 11 functions: loading of files, number helpers.
 * The task list behind them, task_list.c, is a file of its own: with the seed 0x02129194 and the list's pointer 0x02129198 in one
 * file, the compiler would reach the pointer from the seed; the ROM loads it by its own address. */
#include "types.h"
#include "shared/engine.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/loading.h"
#include "shared/nitro_sdk.h"
#include "shared/nitro_system.h"

/* the SDK's file object, as far as it is used here */
typedef struct {
    u8 pad0[0x24];
    u32 top;          /* 0x24: where the file starts and ends in the ROM */
    u32 bottom;       /* 0x28 */
    u8 pad2c[0x1c];
} FileObj;

/* 0x02129194 state of Random_Below */
static u32 sRandomSeed = 0x7F6E5D4D;

void *File_LoadForFrame(const char *path);

/* 0x02081D00 Loads a file into a new block of the main heap, which the caller frees; 0 if it cannot */
void *File_Load(const char *path)
{
    FileObj file;
    void *block;
    s32 size;
    s32 readSize;
    u32 used;

    block = 0;
    FS_InitFile(&file);
    if (FS_OpenFile(&file, path) != 0) {
        size = file.bottom - file.top;
        block = NNS_FndAllocFromExpHeapEx(gHeap, size, 4);
        if (block != 0) {
            Heap_CountAlloc();
        }
        if (Overlay_IsMapLoaded() != 0) {
            used = Heap_GetUsedSize();
            if (used <= gHeapPeak) {
                used = gHeapPeak;
            }
            gHeapPeak = used;
        }
        readSize = FS_ReadFile(&file, block, size);
        if (size != readSize) {
            HeapFree(block);
            block = 0;
        }
        FS_CloseFile(&file);
    }
    return block;
}

/* 0x02081DD4 Loads a file into memory that is only good for this frame (0x0204A05C); nobody frees it */
void *File_LoadForFrame(const char *path)
{
    FileObj file;
    void *block;
    s32 size;

    block = 0;
    FS_InitFile(&file);
    if (FS_OpenFile(&file, path) != 0) {
        size = file.bottom - file.top;
        block = Video_AllocForFrame(size);
        if (FS_ReadFile(&file, block, size) != size) {
            HeapFree(block);
            block = 0;
        }
        FS_CloseFile(&file);
    }
    return block;
}

/* 0x02081E68 Loads a file with characters (tile pictures). Returns the block to free or 0; *out gets the characters in it */
void *File_LoadChars(void *out, const char *path)
{
    void *file;

    file = File_Load(path);
    if (file != 0) {
        if (NNS_G2dGetUnpackedCharacterData(file, out) != 0) {
            return file;
        }
        HeapFree(file);
    }
    return 0;
}

/* 0x02081EBC The same in memory for one frame */
void *File_LoadCharsForFrame(void *out, const char *path)
{
    void *file;

    file = File_LoadForFrame(path);
    if (file != 0) {
        if (NNS_G2dGetUnpackedCharacterData(file, out) != 0) {
            return file;
        }
        HeapFree(file);
    }
    return 0;
}

/* 0x02081F10 Loads a file with a palette. Returns the block to free or 0; *out gets the palette in it */
void *File_LoadPalette(void *out, const char *path)
{
    void *file;

    file = File_Load(path);
    if (file != 0) {
        if (NNS_G2dGetUnpackedPaletteData(file, out) != 0) {
            return file;
        }
        HeapFree(file);
    }
    return 0;
}

/* 0x02081F64 The same in memory for one frame */
void *File_LoadPaletteForFrame(void *out, const char *path)
{
    void *file;

    file = File_LoadForFrame(path);
    if (file != 0) {
        if (NNS_G2dGetUnpackedPaletteData(file, out) != 0) {
            return file;
        }
        HeapFree(file);
    }
    return 0;
}

/* 0x02081FB8 Loads a file with a tile map. Returns the block to free or 0; *out gets the tile map in it */
void *File_LoadScreen(void *out, const char *path)
{
    void *file;

    file = File_Load(path);
    if (file != 0) {
        if (NNS_G2dGetUnpackedScreenData(file, out) != 0) {
            return file;
        }
        HeapFree(file);
    }
    return 0;
}

/* 0x0208200C The same in memory for one frame */
void *File_LoadScreenForFrame(void *out, const char *path)
{
    void *file;

    file = File_LoadForFrame(path);
    if (file != 0) {
        if (NNS_G2dGetUnpackedScreenData(file, out) != 0) {
            return file;
        }
        HeapFree(file);
    }
    return 0;
}

/* 0x02082060 Sum of two angles in degrees, 0 to 359 */
s32 Angle_Add(s32 angle, s32 amount)
{
    angle += amount;
    while (angle < 0 || angle >= 360) {
        if (angle >= 360) {
            angle -= 360;
        } else if (angle < 0) {
            angle += 360;
        }
    }
    return angle;
}

/* 0x02082090 Random number from 0 to n - 1, 16 bits. The result is an s32: the ROM cuts it to u16 here and in the callers again
 * (ov02 02228968). */
s32 Random_Below(s32 n)
{
    u32 seed;

    if (n <= 0) {
        n = 1;
    }
    seed = sRandomSeed * 7 + 5;
    sRandomSeed = seed;
    return (u16)((seed >> 16) % (u32)n);
}

/* 0x020820CC Random number from -(n - 1) to n - 1 */
s32 Random_BelowSigned(s32 n)
{
    s32 value = Random_Below(n);

    if (Random_Below(2) == 0) {
        value = -value;
    }
    return value;
}
