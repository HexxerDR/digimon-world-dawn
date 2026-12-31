#include "types.h"
#include "ov00_t.h"

typedef struct { u8 pad0[4]; s8 kind; u8 pad5[0x2b]; s16 h30; s16 h32; } Ent6;
extern s32 func_ov00_021FA95C(s32);
extern s32 *sub_02032ae4(u32);
extern s32 sub_0203d720(s16);
extern void sub_02051724(u8, s32, s32, s32, s32, void *, s32, s32, s32);
extern s32 sub_0203d4a0(s16, s16);
extern s32 func_0202EAFC(s16);
extern void sub_02050304(u8, s32, s16, s32);
extern void sub_02050368(u8, s32, s32);
extern s32 func_ov00_021FAC88(void);

void func_ov00_021FCC40(u8 a, s32 b, s16 *l, u32 *v)
{
    s32 i;
    for (i = 0; i < 3; i++) {
        Ent6 *e;
        s32 *p;
        s32 r;
        if (l[b + i] == ((s32)0xffff0001 >> 16)) {
            return;
        }
        e = (Ent6 *)func_ov00_021FA95C(l[b + i]);
        if (v[b + i] < 0xffff0001) {
            p = sub_02032ae4(v[b + i]);
            if (p == 0) {
                r = sub_0203d720(e->h32);
            } else {
                r = sub_0203d720((s16)p[1]);
            }
        } else {
            r = sub_0203d720((s16)(v[b + i] + 0xffff));
        }
        sub_02051724(a, 2, 7 + i * 4, 8, 2, (void *)r, 0x80 + i * 0x10, 1, 0);
        sub_02051724(a, 0xb, 7 + i * 4, 0x10, 4, (void *)sub_0203d4a0(0x15, l[b + i]), 0xb0 + i * 0x40, 2, 0x80);
        if (func_0202EAFC(e->h30) != 0) {
            sub_02050304(a, i + 6, 0xd8, 0x48 + i * 0x20);
            sub_02050368(a, i + 6, 1);
        } else if (l[b + i] == func_ov00_021FAC88()) {
            sub_02050304(a, i + 6, 0xd8, 0x48 + i * 0x20);
            sub_02050368(a, i + 6, 0);
        }
        sub_02050304(a, i + 9, 0x16, 0x50 + i * 0x20);
        sub_02050368(a, i + 9, e->kind + 2);
    }
}
