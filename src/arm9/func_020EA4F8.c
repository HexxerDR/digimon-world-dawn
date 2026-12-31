#include "types.h"
#include "arm9_d.h"

typedef struct { s32 w[0x59]; } S020EA4F8;

typedef struct { s32 p; u8 b4; u8 b5; u8 pad6[2]; } E020EA4F8;

typedef struct {
    u8 pad0[0x1c];
    S020EA4F8 *list;
    s32 w20;
    s32 w24;
    u8 pad28[8];
    u32 w30;
    u8 pad34[0x20];
    E020EA4F8 *out;
    u8 pad58[4];
    s32 cnt;
} O020EA4F8;

extern u32 func_arm9_02030C20(S020EA4F8 *);
extern s32 sub_020ea420(s32, s32, s32);
extern u8 sub_020ea36c(S020EA4F8, s32, s32, s32);
extern u8 sub_020ea3d0(S020EA4F8, s32);
extern s32 sub_02030c34(void);
extern s32 sub_020cd5dc(s32 *);
extern s32 sub_020cd5f4(s32 *);

s32 func_arm9_020EA4F8(O020EA4F8 *o, s32 mode)
{
    s32 n;
    E020EA4F8 *out;
    S020EA4F8 *p;
    s32 i;
    s32 cnt;
    u32 k;
    u32 k2;
    

    n = 0;
    out = o->out;
    p = o->list;
    i = 0;
    do {
        if (p->w[0] != 0 && (func_arm9_02030C20(p) & 0x100) == 0 && sub_020ea420(p->w[0], o->w20, mode) != 0) {
            out[n].p = (s32)p;
            out[n].b4 = sub_020ea36c(*p, o->w20, (s32)o->list, o->w24);
            out[n].b5 = sub_020ea3d0(*p, o->w20);
            n++;
        }
        i++;
        p++;
    } while (i < 0x28);
    o->cnt = n;
    if ((o->w30 & 0x10) == 0) {
        return n;
    }
    k = 0;
    if (mode == 1) {
        k = 6 - sub_02030c34();
    } else if (mode == 6) {
        k = 1;
    } else if ((u16)(mode + 0xfffe) <= 3) {
        k2 = k;
        if (mode != 2) {
            if (mode == 3) {
                k2 = 1;
            } else if (mode == 4) {
                k2 = 2;
            } else if (mode == 5) {
                k2 = 3;
            }
        }
        
        if (*(s32 *)(o->w20 + k2 * 0x78) != 0) {
            k = sub_020cd5dc((s32 *)(o->w20 + k2 * 0x78)) - sub_020cd5f4((s32 *)(o->w20 + k2 * 0x78));
        }
    }
    i = 0;
    if ((s32)k > 0) {
        do {
            i++;
            out[n].p = 0;
            out[n].b4 = 0;
            n++;
        } while (i < (s32)k);
    }
    return n;
}
