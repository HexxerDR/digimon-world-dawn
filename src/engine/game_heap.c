/* arm9 0x02080718-0x02080818, 5 functions: the heaps. Compiler flag: -ipa file.
 * A file of its own: the functions reach all five variables from the start of the .bss, 0x0218EA0C, while 0x02080548 in front of
 * them (startup.c) loads 0x0218EA0C and 0x0218EA10 by their own addresses, as every other file does.
 * The game allocates with HeapAlloc and frees with HeapFree, two inline functions of shared/heap.h. */
#include "types.h"
#include "shared/heap.h"
#include "shared/nitro_sdk.h"
#include "shared/nitro_system.h"

enum {
    OS_ARENA_MAIN = 0,          /* the SDK's name for the main memory */
    SMALL_HEAP_SIZE = 0x400,
    ARENA_ALIGN = 16            /* addresses and sizes of the memory for the heaps are multiples of it */
};

/* All five have the same size; then the compiler puts the first one behind the others */
/* 0x0218EA1C handle of the small heap; nothing reads it */
static s32 sSmallHeap;
/* 0x0218EA0C handle of the main heap */
s32 gHeap;
/* 0x0218EA10 the most bytes that were ever in use */
u32 gHeapPeak;
/* 0x0218EA14 free bytes of the new main heap */
static s32 sHeapFreeAtStart;
/* 0x0218EA18 blocks that are allocated now */
static s32 sHeapBlocks;

/* 0x02080718 Makes the small heap and the main heap; the main heap takes all that is left of the main memory */
void Heap_Init(void)
{
    void *smallMemory;
    void *memory;
    void *arenaLow;
    void *arenaHigh;
    u32 size;
    s32 smallHeap;
    s32 heap;

    smallMemory = OS_AllocFromArenaLo(OS_ARENA_MAIN, SMALL_HEAP_SIZE, ARENA_ALIGN);
    arenaLow = OS_GetArenaLo(OS_ARENA_MAIN);
    arenaHigh = OS_GetArenaHi(OS_ARENA_MAIN);
    size = ((u32)arenaHigh & ~(ARENA_ALIGN - 1)) - (((u32)arenaLow + (ARENA_ALIGN - 1)) & ~(ARENA_ALIGN - 1));
    memory = OS_AllocFromArenaLo(OS_ARENA_MAIN, size, ARENA_ALIGN);

    smallHeap = NNS_FndCreateExpHeapEx(smallMemory, SMALL_HEAP_SIZE, 0);
    sSmallHeap = smallHeap;
    heap = NNS_FndCreateExpHeapEx(memory, size, 0);
    gHeap = heap;
    sHeapFreeAtStart = NNS_FndGetTotalFreeSizeForExpHeap(heap);
    gHeapPeak = 0;
}

/* 0x020807B4 Called after every block that was allocated */
void Heap_CountAlloc(void)
{
    sHeapBlocks++;
}

/* 0x020807CC Called before a block is freed */
void Heap_CountFree(void)
{
    sHeapBlocks--;
}

/* 0x020807E4 Number of blocks that are allocated now */
s32 Heap_GetBlockCount(void)
{
    return sHeapBlocks;
}

/* 0x020807F4 Bytes of the main heap that are in use now */
s32 Heap_GetUsedSize(void)
{
    s32 freeSize = NNS_FndGetTotalFreeSizeForExpHeap(gHeap);

    return sHeapFreeAtStart - freeSize;
}
