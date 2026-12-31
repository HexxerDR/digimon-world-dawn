#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; u8 pad20[4]; s8 f24; u8 f25; u8 pad26[2]; s8 f28; u8 f29; s8 f2a; u8 pad2b[5]; s32 f30; s32 a34[1]; } S02293BF4;
extern s32 g_02298b58;
extern S02293BF4 *sub_0208245c(void);
extern s32 sub_020cd5f4(s32);
extern void sub_02295f84(s32);
extern void sub_0207ad14(s32);
extern void sub_0204f99c(u8);
extern void sub_0204f384(s8);
extern void sub_020502c4(u8, s8);
extern void sub_0204e864(u8 *, u8 *);
extern void sub_0204a984(u8, s32, s32, s32, s32, s32);
extern void sub_0228caa0(void);

void func_ov06_02293BF4(void)
{
    S02293BF4 *o;
    s32 i;
    s32 n;
    u8 b[2];
    o = sub_0208245c();
    n = sub_020cd5f4(o->f1c);
    for (i = 0; i < n; i++) {
        sub_02295f84(o->a34[i]);
        o->a34[i] = 0;
    }
    if (o->f30 >= 0) {
        sub_0207ad14(o->f30);
        o->f30 = -1;
    }
    if (o->f25 != 0xff) {
        sub_0204f99c(o->f25);
        o->f25 = 0xff;
    }
    if (o->f24 >= 0) {
        sub_0204f384(o->f24);
        o->f24 = -1;
    }
    if (o->f2a >= 0) {
        sub_020502c4(o->f29, o->f2a);
        o->f2a = -1;
    }
    if (o->f29 != 0xff) {
        sub_0204f99c(o->f29);
        o->f29 = 0xff;
    }
    if (o->f28 >= 0) {
        sub_0204f384(o->f28);
        o->f28 = -1;
    }
    sub_0204e864(&b[1], &b[0]);
    sub_0204a984(b[1], 0, 0, 0x20, 0x18, 0);
    sub_0204a984(b[0], 0, 0, 0x20, 0x18, 0);
    sub_0228caa0();
    g_02298b58 = 0;
}
