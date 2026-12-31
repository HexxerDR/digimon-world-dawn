#include "types.h"
#include "ov00_t.h"

typedef struct { u8 pad0[6]; s16 prio; u8 pad1[0x18]; u32 flags; } SortItem;
extern SortItem *D_0221420C[];

void func_ov00_0220042C(void)
{
    s16 i;
    s16 j;
    for (i = 0; i < 0x2f; i = i + 1) {
        for (j = 0x2f; i < j; j = j - 1) {
            s32 swap = 0;
            SortItem *a = D_0221420C[j - 1];
            if ((a->flags & 1) == 0) {
                swap = 1;
            } else {
                SortItem *b = D_0221420C[j];
                if ((b->flags & 1) != 0 && b->prio < a->prio) swap = 1;
            }
            if (swap) {
                SortItem *t = D_0221420C[j];
                D_0221420C[j] = a;
                D_0221420C[j - 1] = t;
            }
        }
    }
}
