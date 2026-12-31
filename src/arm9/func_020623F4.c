#include "types.h"
#include "arm9_cb.h"

typedef struct CbSlot { u8 pad[0x24]; u32 flags; u8 pad2[0x108]; } CbSlot;
extern CbSlot g_arm9_02176A10[];

CbSlot *func_arm9_020623F4(u32 mask)
{
    s32 i;
    CbSlot *p = g_arm9_02176A10;

    for (i = 0; i < 0x30; i++) {
        if ((p->flags & 1) && mask == (mask & p->flags)) {
            return &g_arm9_02176A10[i];
        }
        p++;
    }
    return 0;
}
