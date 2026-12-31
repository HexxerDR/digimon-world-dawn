#include "types.h"
#include "ov06_v.h"

typedef struct { s32 f0; u8 pad4[0x14]; } E02290F30;
typedef struct { u8 pad0[0x44]; s16 f44; u8 pad46[2]; u8 pad48[4]; E02290F30 *f4c; } S02290DCC;
extern S02290DCC *sub_02290dcc(void);

s32 func_ov06_02290F30(void)
{
    S02290DCC *p = sub_02290dcc();
    if (p->f4c == 0) {
        return 0;
    }
    return p->f4c[p->f44].f0;
}
