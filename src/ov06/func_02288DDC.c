#include "types.h"
#include "ov06_v.h"

typedef struct { s32 f0; u8 pad4[8]; } E02288DDC;
typedef struct { u8 pad0[0x40]; s16 f40; u8 pad42[6]; E02288DDC *f48; s32 f4c; } S02288CD8;
extern S02288CD8 *sub_02288cd8(void);

s32 func_ov06_02288DDC(void)
{
    S02288CD8 *p = sub_02288cd8();
    if (p->f48 == 0) {
        return -1;
    }
    if (p->f4c == 0) {
        return -1;
    }
    return p->f48[p->f40].f0;
}
