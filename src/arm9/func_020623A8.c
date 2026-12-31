#include "types.h"
#include "arm9_cb.h"

typedef struct CbSlot { u8 pad[0x24]; u32 flags; u8 pad2[0x108]; } CbSlot;
extern CbSlot g_arm9_0217A310[];

CbSlot *func_arm9_020623A8(u32 mask)
{
    s32 i;
    CbSlot *p = g_arm9_0217A310;

    for (i = 0; i < 0x30; i++) {
        if ((p->flags & 1) && mask == (mask & p->flags)) {
            return &g_arm9_0217A310[i];
        }
        p++;
    }
    return 0;
}
