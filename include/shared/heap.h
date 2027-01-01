/* The main heap (game_heap.c): taking a block and freeing it. */
#ifndef SHARED_HEAP_H
#define SHARED_HEAP_H
#include "types.h"
#include "shared/engine.h"
#include "shared/nitro_system.h"

/* ---- variables ---- */

extern s32 gHeap;       /* handle of the heap */
extern u32 gHeapPeak;   /* the most bytes that were ever in use while a map was loaded */

/* ---- functions, by the file that defines them ---- */

/* engine/game_heap.c */
void Heap_Init(void); /* makes the heaps */
void Heap_CountAlloc(void);
void Heap_CountFree(void);
s32 Heap_GetBlockCount(void);
s32 Heap_GetUsedSize(void);

/* ---- inline functions ---- */

/* They are inline functions because the ROM repeats their steps, instruction for instruction, at every place that uses them. */

/* A block of the main heap. align: 4, 0x10, or -8 and -16 for a block at the end of the heap */
static inline void *HeapAlloc(u32 size, s32 align)
{
    void *block = NNS_FndAllocFromExpHeapEx(gHeap, size, align);
    if (block != 0) {
        Heap_CountAlloc();
    }
    if (Overlay_IsMapLoaded() != 0) {
        u32 used = Heap_GetUsedSize();
        if (used <= gHeapPeak) {
            used = gHeapPeak;
        }
        gHeapPeak = used;
    }
    return block;
}

/* block: 0 is allowed */
static inline void HeapFree(void *block)
{
    if (block != 0) {
        Heap_CountFree();
    }
    NNS_FndFreeToExpHeap(gHeap, block);
}

#endif
