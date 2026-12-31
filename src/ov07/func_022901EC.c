#include "types.h"
#include "ov07_u.h"

typedef struct {
    u16 f00;
    u8 pad02[2];
    s32 f04;
    s32 f08;
    u8 f0c;
    u8 pad0d[3];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u8 pad2a[2];
    s32 f2c;
} Desc022901EC;

extern s8 g_022A4784[];
extern s16 g_022A4436[];

u8 sub_0204f510(Desc022901EC *);

u8 func_ov07_022901EC(s32 idx, u32 flag, s32 c, s32 d)
{
    Desc022901EC t;
    u32 side = flag & 1;

    if (side != 0) {
        if (g_022A4784[0] == -1) {
            return 0xff;
        }
    } else {
        if (g_022A4784[1] == -1) {
            return 0xff;
        }
    }
    t.f00 = flag;
    t.f04 = c;
    t.f08 = d;
    t.f0c = side != 0 ? g_022A4784[0] : g_022A4784[1];
    t.f10 = g_022A4436[idx * 4];
    t.f14 = g_022A4436[idx * 4 + 1];
    t.f18 = g_022A4436[idx * 4 + 2];
    t.f1c = g_022A4436[idx * 4 + 3];
    t.f20 = 0;
    t.f22 = 0;
    t.f24 = 0xffff;
    t.f26 = 0xffff;
    t.f28 = 0xffff;
    t.f2c = 0;
    return sub_0204f510(&t);
}
