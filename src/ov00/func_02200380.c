#include "types.h"
#include "ov00_t.h"

typedef struct { u8 pad0[6]; s16 prio; u8 pad1[0x18]; u32 flags; } SortItem;
extern SortItem *D_022142CC[];

void func_ov00_02200380(void)
{
    s16 i;
    s16 j;
    for (i = 0; i < 0x2f; i = i + 1) {
        for (j = 0x2f; i < j; j = j - 1) {
            s32 swap = 0;
            SortItem *a = D_022142CC[j - 1];
            if ((a->flags & 1) == 0) {
                swap = 1;
            } else {
                SortItem *b = D_022142CC[j];
                if ((b->flags & 1) != 0 && b->prio < a->prio) swap = 1;
            }
            if (swap) {
                SortItem *t = D_022142CC[j];
                D_022142CC[j] = a;
                D_022142CC[j - 1] = t;
            }
        }
    }
}
