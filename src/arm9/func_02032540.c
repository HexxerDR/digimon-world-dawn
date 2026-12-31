#include "types.h"
#include "arm9_d.h"

extern u32 *sub_02032db8(s32);
extern s32 sub_020326c0(u8 *, u8 *);
extern s32 sub_02082090_s(s32);

s32 func_arm9_02032540(u8 *a)
{
    u32 *d;
    s32 ids[3];
    u8 ok[4];
    s32 n;
    s32 i;
    s32 j;
    u8 *e;
    u8 *q;
    u8 *p;
    s32 r;

    d = sub_02032db8(*(s32 *)(a + 4));
    i = 0;
    do {
        ids[i] = -1;
        i = i + 1;
    } while (i < 3);
    n = 0;
    if (d[1] == -1 && d[2] == -1 && d[3] == -1) {
        return 0x3a4;
    }
    i = 0;
    e = (u8 *)d + 0x28;
    do {
        if (d[i + 1] != -1) {
            p = e;
            j = 0;
            q = ok;
            do {
                *q = 0;
                if (sub_020326c0(a, p) != 0) {
                    *q = 1;
                }
                j = j + 1;
                q = q + 1;
                p = p + 8;
            } while (j < 3);
            if (ok[0] != 0 && ok[1] != 0 && ok[2] != 0) {
                ids[n] = d[i + 1];
                n = n + 1;
            }
        }
        i = i + 1;
        e = e + 0x18;
    } while (i < 3);
    if (n == 0) {
        return -1;
    }
    if (n == 1) {
        return ids[0];
    }
    r = sub_02082090_s(n * 100);
    return ids[r / 100];
}
