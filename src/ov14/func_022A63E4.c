#include "types.h"
#include "ov14_z.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} Ov14Ent;

s32 func_ov14_022A63E4(u8 *p, s32 mode)
{
    s32 i;
    s32 cnt;
    Ov14Ent *base;
    s32 *e;
    s32 n;
    Ov14Ent *ent;
    base = *(Ov14Ent **)(p + 0x40);
    cnt = 0;
    sub_02007528(base, 0, 0x80);
    i = 0;
    do {
        e = sub_020344b0(i);
        if (e == NULL) {
            break;
        }
        n = sub_02032ae4(e[1]);
        if (n != 0 && func_ov14_022A6378(e[0], mode) != 0) {
            base[cnt].a = e[0];
            base[cnt].b = e[2];
            base[cnt].c = *(s8 *)((u8 *)e + 0xc);
            base[cnt].d = n;
            cnt++;
        }
        i++;
    } while (i < 8);
    *(s32 *)(p + 0x48) = cnt;
    return cnt;
}
