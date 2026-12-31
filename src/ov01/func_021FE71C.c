#include "types.h"
#include "ov01_w.h"

typedef struct { u8 pad0[6]; s16 prio; u8 pad1[0x20]; u32 flags; } SortItem;
extern SortItem *DAT_0221A978[];

void func_ov01_021FE71C(void)
{
    s16 i;
    s16 j;
    for (i = 0; i < 4; i = i + 1) {
        for (j = 4; i < j; j = j - 1) {
            s32 swap = 0;
            SortItem *a = DAT_0221A978[j - 1];
            if ((a->flags & 1) == 0) {
                swap = 1;
            } else {
                SortItem *b = DAT_0221A978[j];
                if ((b->flags & 1) != 0 && b->prio < a->prio) swap = 1;
            }
            if (swap) {
                SortItem *t = DAT_0221A978[j];
                DAT_0221A978[j] = a;
                DAT_0221A978[j - 1] = t;
            }
        }
    }
}
