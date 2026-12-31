#include "types.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
} E_0205F820;

extern E_0205F820 data_02139854[];
extern s32 sub_0205f8fc(s32, s32);
extern s32 *sub_0205f190(s32, s32);

s32 func_arm9_0205F820(s32 a, s32 b, s32 c)
{
    s32 i;
    E_0205F820 *e;
    s32 *q;
    E_0205F820 *t;
    E_0205F820 *p;
    s32 m = -1;
    s32 cc = c;

    if (a == 0 || a == m) {
        return 0;
    }
    if (b == 0 || b == m) {
        return 0;
    }
    if (sub_0205f8fc(a, b) == 0) {
        return 0;
    }
    t = data_02139854;
    p = t;
    for (i = 0; i < 99; i++) {
        if (b == p->w0) {
            e = &t[i];
            break;
        }
        p++;
    }
    q = sub_0205f190(a, cc);
    if (q == 0) {
        if (e->w8 == 0 || e->w8 == -1 || e->w8 == a) {
            e->w8 = a;
            return 1;
        }
    } else {
        if (e->w8 == 0 || e->w8 == m) {
            q[2] = 0;
            e->w8 = a;
            return 1;
        }
    }
    return 0;
}
