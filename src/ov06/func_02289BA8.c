#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x40]; s16 f40; s16 f42; s16 f44; u8 pad46[2]; s32 f48; s32 f4c; } Obj02289BA8;
extern s32 g_0218ea0c;
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, s32);

void func_ov06_02289BA8(Obj02289BA8 *o)
{
    s32 p = o->f48;
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_0218ea0c, p);
        o->f48 = 0;
    }
    o->f4c = 0;
    o->f40 = 0;
    o->f42 = 0;
    o->f44 = 0;
}
