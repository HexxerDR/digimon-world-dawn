#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x44]; s16 f44; s16 f46; s16 f48; u8 pad4a[2]; s32 f4c; s32 f50; } Obj02292380;
extern s32 g_0218ea0c;
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, s32);

void func_ov06_02292380(Obj02292380 *o)
{
    s32 p = o->f4c;
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218ea0c, p);
        o->f4c = 0;
    }
    o->f50 = 0;
    o->f44 = 0;
    o->f46 = 0;
    o->f48 = 0;
}
