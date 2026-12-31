#include "types.h"

typedef struct {
    s32 w0;
    u16 h4;
} E_020CD894;

typedef struct {
    s32 w0;
    u8 pad4[0x2c];
    s32 t[8];
    u8 pad50[0x74 - 0x50];
    s32 w74;
} P020CD894;

extern E_020CD894 g_arm9_021393DC[];
extern s32 sub_020cda0c(s32);
extern s32 sub_020cda6c(P020CD894 *);
extern s32 sub_020cda84(P020CD894 *, E_020CD894 *);
extern s32 sub_020cddd4(E_020CD894 *, s32);
extern s32 sub_0202e610(s32, s32, s32);
extern E_020CD894 *sub_020cdda0(E_020CD894 *, s32);
extern void sub_020cdbc8(P020CD894 *);

s32 func_arm9_020CD894(P020CD894 *p, s32 b)
{
    s32 i;
    s32 n;
    s32 m;

    if (p == 0 || p->w0 == 0 || b == 0) {
        return 0;
    }
    if (sub_020cda0c(b) != 0) {
        return 0;
    }
    for (i = 0; i < 8 && p->t[i] != 0; i++) {
    }
    if (i == 8) {
        return 0;
    }
    n = sub_020cda6c(p);
    m = sub_020cda84(p, g_arm9_021393DC);
    if (m + sub_020cddd4(g_arm9_021393DC, b) > n) {
        return 0;
    }
    p->t[i] = b;
    if (sub_0202e610(p->w0, 0, 0x40) > 0) {
        p->w74 = sub_020cdda0(g_arm9_021393DC, b)->w0;
    }
    sub_020cdbc8(p);
    return 1;
}
