#include "types.h"
#include "arm9_d.h"

/* Same entry layout as func_arm9_02053444's. */
typedef struct {
    u32 y : 8;
    u32 m : 8;
    u32 x : 9;
    u32 r : 7;
    u16 h4;
    u16 h6;
} Ent0205353C;

extern void sub_02053068(u8 *);
extern void sub_020754a4(u32 *, u16);
extern void sub_020752f8(u32 *, u16);
extern void sub_02053700(u16, u16, s32);
extern void sub_02053660(u16, u16, s32);

void func_arm9_0205353C(u8 *o)
{
    s32 i;
    Ent0205353C *e;
    s32 off;
    Ent0205353C *q;
    s32 n;
    s32 x;
    s32 y;

    sub_02053068(o);
    e = (Ent0205353C *)(o + 0x1c);
    n = *(s8 *)(o + 6);
    i = 0;
    if ((n + 1) / 2 > 0) {
        off = 0;
        q = e;
        do {
            if (e[i].h6 != 0xffff) {
                x = (s16)(*(s16 *)(o + 0x18) + off);
                y = *(s16 *)(o + 0x1a);
                if (x < -64) x = -64;
                else if (x > 0x100) x = 0x100;
                if (y < -64) y = -64;
                else if (y > 0xc0) y = 0xc0;
                q->x = x;
                q->y = y;
                if (o[0x9c] & 2) {
                    sub_020754a4((u32 *)q, *(u16 *)(o + 0x16));
                } else {
                    sub_020752f8((u32 *)q, *(u16 *)(o + 0x16));
                }
            }
            n = *(s8 *)(o + 6);
            i++;
            off += 0x10;
            q++;
        } while (i < (n + 1) / 2);
    }
    if (o[0x9c] & 2) {
        sub_02053700(*(u16 *)(o + 2), n, *(s32 *)(o + 0xa0));
    } else {
        sub_02053660(*(u16 *)(o + 2), n, *(s32 *)(o + 0xa0));
    }
}
