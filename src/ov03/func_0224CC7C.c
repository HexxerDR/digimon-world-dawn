#include "types.h"

typedef struct Q { s32 f0; u8 pad[12]; u8 *f10; u8 pad2[0x2c]; } Q;
extern Q *data_02253C0C;
extern u8 *sub_0224aabc(s32);
extern s32 sub_020039bc(s32);
extern void sub_0224c3cc(u8 *, u8 *);
extern void sub_02003a04(s32);

u8 *func_ov03_0224CC7C(s32 a, s32 b, s32 c, u32 d, u8 e)
{
    u8 *cur;
    u8 *o;
    s32 r4;

    o = sub_0224aabc(data_02253C0C[a].f0);
    *(s32 *)(o + 8) = b;
    *(s32 *)(o + 0xc) = c;
    o[0x10] = d;
    o[0x11] = e;
    r4 = sub_020039bc(1);
    cur = data_02253C0C[a].f10;
    for (;;) {
        if (d < cur[0x10]) {
            sub_0224c3cc(cur, o);
            break;
        }
        cur = *(u8 **)(cur + 4);
    }
    sub_02003a04(r4);
    return o;
}

