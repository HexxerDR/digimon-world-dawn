#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x50]; s32 a50[8]; } E02287334;
extern s32 sub_020cd124(void);
extern E02287334 *sub_020cd158(s32);
extern s32 sub_02082090(u16);
extern s32 sub_020cd7fc(s32);

s32 func_ov06_02287334(s32 idx)
{
    s32 a[32];
    s32 cnt;
    s32 i;
    s32 j;
    u16 n;
    s32 v;
    E02287334 *e;
    cnt = sub_020cd124();
    if (cnt == 0) {
        return -1;
    }
    if (cnt == 1) {
        return 0;
    }
    if (idx >= 0) {
        if (idx < cnt) {
            idx = -1;
        }
        return idx;
    }
    for (i = 0; i < 32; i++) {
        a[i] = 0;
    }
    n = 0;
    for (i = 0; i < cnt; i++) {
        e = sub_020cd158(i);
        j = 0;
        do {
            v = e->a50[j];
            if (v == 0) {
                break;
            }
            j++;
            a[n] = v;
            n = n + 1;
        } while (j < 8);
    }
    if (n != 0) {
        v = sub_020cd7fc(a[sub_02082090(n)]);
        for (i = 0; i < cnt; i++) {
            s32 w = (s32)sub_020cd158(i);
            if (w == v) {
                return i;
            }
        }
        return -1;
    }
    return sub_02082090(cnt);
}
