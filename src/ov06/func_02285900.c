#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[2]; s8 f2; u8 pad3[5]; u16 f8; } Rect02285900;
typedef struct { u8 pad0[0x2e]; u8 f2e; u8 pad2f; s16 f30; u8 pad32[7]; s8 f39; } S02285900;
typedef struct {
    u8 a0; u8 pad1; s16 f2; s16 f4; s16 f6; s16 f8; s16 fa; s32 fc; s16 f10; s16 f12; s16 f14; s16 f16;
    s16 f18; s16 f1a; s16 f1c; s16 f1e; s16 f20; s16 f22; s16 f24; u16 f26; s16 f28; s16 f2a; u8 f2c; u8 pad2d[3];
} Q02285900;
extern Rect02285900 *sub_0204fbdc(u8);
extern void sub_02069fc8(s32);
extern void sub_02069dc8(s32);
extern void sub_0206a030(s32, s32);
extern void sub_02069768(s32, Q02285900 *);

void func_ov06_02285900(S02285900 *p, s32 n)
{
    Rect02285900 *r;
    Q02285900 q;
    r = sub_0204fbdc(p->f2e);
    if (n == 0) {
        if (p->f39 != 0) {
            sub_02069fc8(1);
            sub_02069dc8(1);
            p->f39 = 0;
        }
    } else if (p->f39 != 0) {
        sub_0206a030(1, n);
    } else {
        if (p->f30 == 0) {
            q.f4 = 7;
            q.f8 = 3;
        } else {
            q.f4 = 6;
            q.f8 = 2;
        }
        q.a0 = p->f2e;
        q.f2 = 2;
        q.f6 = 2;
        q.fc = n;
        q.f10 = 3;
        q.f12 = 4;
        q.f14 = 5;
        q.f16 = 5;
        q.f18 = 0;
        q.f1a = 0;
        q.f1c = 0;
        q.f1e = 0;
        q.f20 = 0;
        q.f22 = 1;
        q.f24 = r->f2;
        q.f26 = r->f8;
        q.f28 = 2;
        q.f2a = 1;
        q.f2c = 1;
        sub_02069768(1, &q);
        p->f39 = 1;
    }
}
