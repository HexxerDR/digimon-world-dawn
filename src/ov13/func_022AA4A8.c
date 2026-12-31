#include "types.h"

typedef struct {
    u32 f0;
    u8 pad4[0x50];
    u16 slots[4];
} Obj022AA4A8;

extern Obj022AA4A8 *sub_02032b4c(s32);

s32 func_ov13_022AA4A8(s32 a, s32 key)
{
    s32 i;
    s32 n;
    Obj022AA4A8 *p;

    if (key == 0xffff) {
        return 0;
    }
    n = 0;
    p = sub_02032b4c(a);
    if (p == NULL) {
        return n;
    }
    if (p->f0 != 0) {
        for (i = 0; i < 4; i++) {
            n++;
            if (key == p->slots[i]) {
                break;
            }
            if (p->slots[i] == 0xffff) {
                p->slots[i] = key;
                break;
            }
        }
        if (i == 4) {
            return -1;
        }
    }
    return n;
}