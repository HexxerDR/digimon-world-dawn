#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[6];
    u8 *p8;
    u8 pad0c[0x438 - 0xc];
    s32 w438[6];
    s16 h450[6];
    s32 w45c[6];
    s16 h474[6];
    s32 w480[6];
    s16 h498[6];
    s32 w4a4[6];
    s16 h4bc[6];
    u8 pad4c8[0x4dc - 0x4c8];
} P06D2D8;

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad4;
    u8 b5;
    u8 pad6[2];
    s16 h8;
    u8 pada[0x18 - 0xa];
    u8 b18;
} E06D2D8;

extern P06D2D8 g_arm9_0217F9A0[];
extern u8 *sub_02032ba4(s32);
extern E06D2D8 *func_arm9_02032E4C(u16);
extern s32 sub_0203d77c(s16);
extern s16 *sub_0204a05c(u32);
extern void sub_0203d86c(u32, u32, u8 *, s32);

void func_arm9_0206D2D8(s16 idx, u8 *obj)
{
    s32 t;
    s32 k;
    u16 *q;
    u8 *info;
    P06D2D8 *p;
    E06D2D8 *e;
    s32 j;
    s32 i;
    u16 id;

    p = &g_arm9_0217F9A0[idx];
    if ((p->b1 & 1) == 0) return;
    p->b1 |= 2;
    p->p8 = obj;
    info = sub_02032ba4(*(s32 *)(obj + 4));
    j = 0;
    for (i = 0; i < 6; i++) {
        if (i == 5) {
            id = *(u16 *)(info + 0x2e);
        } else if (i == 4) {
            id = 0xffff;
        } else {
            t = j++;
            id = ((u16 *)(p->p8 + 0x54))[t];
        }
        e = func_arm9_02032E4C(id);
        if (e != 0) {
            p->w438[i] = sub_0203d77c(id);
            p->h450[i] = i;
            p->w45c[i] = (s32)sub_0204a05c(6);
            p->h474[i] = i;
            sub_0203d86c(e->h2, 3, (u8 *)p->w45c[i], 0);
            p->w480[i] = (s32)sub_0204a05c(6);
            p->h498[i] = i;
            if (e->b5 == 0) {
                sub_0203d86c(e->h8, 3, (u8 *)p->w480[i], 0);
            } else {
                q = (u16 *)p->w480[i];
                k = 0;
                do {
                    q[k] = 0x18;
                    k++;
                } while (k < 3);
                q[3] = 0xffff;
            }
            p->w4a4[i] = (s32)sub_0204a05c(10);
            p->h4bc[i] = i;
            sub_0203d86c(e->b18, 3, (u8 *)p->w4a4[i] + 4, 0);
            *(s16 *)p->w4a4[i] = 0;
            *(s16 *)(p->w4a4[i] + 2) = 0x2b;
            *(s16 *)(p->w4a4[i] + 4) = 0x35;
        } else {
            p->h450[i] = -1;
            p->h474[i] = -1;
            p->h498[i] = -1;
            p->h4bc[i] = -1;
        }
    }
}
