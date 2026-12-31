#include "types.h"
#include "arm9_d.h"

typedef struct {
    s32 w0;
    u16 h4;
    s16 h6;
} Ent0205F300;

extern s32 sub_0205f2cc(u32);
extern s32 sub_0205f294(s32);
extern s32 sub_0202e9d0(s32);
extern void sub_020075bc(void *, void *, s32);
extern Ent0205F300 data_02139CF8[];

Ent0205F300 *func_arm9_0205F300(u32 id, s32 n)
{
    s32 j;
    Ent0205F300 *tab;
    Ent0205F300 *e;
    Ent0205F300 *m;
    Ent0205F300 *e2;
    u8 tmp[8];
    s32 idx;

    if (id < 0x56 || id >= 0x8f) {
        return 0;
    }
    tab = data_02139CF8;
    idx = sub_0205f2cc(id);
    if (idx == -1) {
        if (n > 0) {
            idx = sub_0205f294(n);
            if (idx == -1) {
                return 0;
            }
            tab[idx].w0 = sub_0202e9d0(-1);
            e = &tab[idx];
            j = idx;
            e->h4 = id;
            if (idx > 0) {
                do {
                    if (tab[j].h4 < tab[j - 1].h4) {
                        idx = j - 1;
                        sub_020075bc(e, tmp, 8);
                        m = &tab[idx];
                        sub_020075bc(m, e, 8);
                        sub_020075bc(tmp, m, 8);
                    }
                    j--;
                    e--;
                } while (j > 0);
            }
        } else {
            return 0;
        }
    }
    tab[idx].h6 += n;
    e2 = &tab[idx];
    if (e2->h6 <= 0) {
        tab[idx].w0 = 0;
        e2->h4 = 0xffff;
        e2->h6 = 0;
        for (; idx < 0x38; idx++) {
            tab[idx].w0 = tab[idx + 1].w0;
            tab[idx].h4 = tab[idx + 1].h4;
            tab[idx].h6 = tab[idx + 1].h6;
        }
        return 0;
    }
    if (e2->h6 >= 0x63) {
        e2->h6 = 0x63;
    }
    return (Ent0205F300 *)((u8 *)tab + idx * 8);
}
