#ifndef SHARED_HEAP_H
#define SHARED_HEAP_H
/* Freeing a block of the main heap.
   Why an inline function and not a line of code: wherever its caller has already tested the pointer, the ROM tests the same
   register a second time (02039E70, 0204F384, 0207D67C, 02081E68 ...). That is the test inside an inline function. The same
   body stands in overlays 0, 1 and 7, so it came from a header. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_game.h"
#include "shared/globals.h"

/* Its partner (lw): a block of the main heap, counted by 020807B4; while 0202A5F4 is on, 0218EA10 keeps the most
   bytes ever in use. An inline function because the ROM repeats these steps instruction for instruction in about 40 functions
   of arm9 (0202D068, 0203922C twice, 0203BFC4, 0203C984, 02051330 twice, 0205B53C, 0207D5A4, 020D9B48 ...) and in 0203922C
   the heap's address comes before the address of a store that stands in front of the call, as arguments of an inline call do.
   align: 4, 0x10, -8 and -16 in the ROM. */
static inline void *HeapAlloc(u32 size, s32 align)
{
    void *block = sub_020c6d68(g_0218EA0C, size, align);
    if (block != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        u32 used = sub_020807f4();
        if (used <= g_0218EA10) {
            used = g_0218EA10;
        }
        g_0218EA10 = used;
    }
    return block;
}

static inline void HeapFree(void *block)
{
    if (block != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, block);
}

#endif
