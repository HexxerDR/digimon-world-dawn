#include "types.h"
#include "arm9_cb.h"

typedef struct CbEnt { s32 key; u8 pad[0x160]; } CbEnt;

CbEnt *func_arm9_020CDC34(CbEnt *tbl, s32 key)
{
    s32 i;
    CbEnt *p;

    if (tbl == 0) {
        return 0;
    }
    p = tbl;
    for (i = 0; i < 0x28; i++) {
        if (p->key != 0 && key == p->key) {
            return &tbl[i];
        }
        p++;
    }
    return 0;
}
