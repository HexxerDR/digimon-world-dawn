#include "types.h"

typedef struct {
    u8 pad0[8];
    s32 a[21];
    u8 pad5c[0x74 - 0x5c];
    s32 w74;
    s32 pad78;
    s32 b[2];
    s32 c[2];
    s32 w8c;
    s32 w90;
} S020CB4FC;

extern void sub_0207ac54(s32);

void func_arm9_020CB4FC(S020CB4FC *p)
{
    s32 i;

    for (i = 0; i < 21; i++) {
        if (p->a[i] >= 0) {
            sub_0207ac54(p->a[i]);
            p->a[i] = -1;
        }
    }
    if (p->w74 >= 0) {
        sub_0207ac54(p->w74);
        p->w74 = -1;
    }
    for (i = 0; i < 2; i++) {
        if (p->b[i] >= 0) {
            sub_0207ac54(p->b[i]);
            p->b[i] = -1;
        }
    }
    if (p->w90 >= 0) {
        sub_0207ac54(p->w90);
        p->w90 = -1;
    }
    for (i = 0; i < 2; i++) {
        if (p->c[i] >= 0) {
            sub_0207ac54(p->c[i]);
            p->c[i] = -1;
        }
    }
    if (p->w8c >= 0) {
        sub_0207ac54(p->w8c);
        p->w8c = -1;
    }
}
