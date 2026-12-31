#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x20]; s32 *f20; s32 f24; u8 pad28[0xc]; s32 f34; } Obj02295D88;
typedef enum { Z0, Z1 } ZE;
extern void sub_020cfe24(s32, s32, s32, s32);
extern void sub_020cfec4(s32, s32, s32, s32);
extern s32 sub_020ceb30(s32);
extern void *sub_0203dee4(u16);
extern void sub_0207f064(s32, s32, void *, s32, s32, s32, s32);

s32 func_ov06_02295D88(Obj02295D88 *o, s32 sel, s32 flag)
{
    ZE z; /* fo157 enum 0/1 local keeps arm order */
    s32 i;
    if (flag != 0) z = Z0; else z = Z1;
    for (i = 0; i < o->f24; i++) {
        if (i == sel) {
            sub_020cfe24(o->f34, i, 0xdc, z);
        } else {
            sub_020cfe24(o->f34, i, 0xec, z);
        }
        sub_020cfec4(o->f34, i, (i - sel) * 0x20 + 0x60, z);
    }
    sub_0207f064(0x12, 0xc, sub_0203dee4(sub_020ceb30(o->f20[sel])), 2, 0x3c, 0x81, 9);
    return sel;
}
