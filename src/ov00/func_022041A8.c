#include "types.h"
#include "ov00_t.h"

typedef struct { u32 w; u32 h; u8 cells[1]; } Map;
typedef struct { u8 flag; u8 pad1[3]; u16 cur; u8 pad6[6]; Map *map; } Wlk;
typedef struct { s16 x0; s16 y0; s16 x1; s16 y1; } Rect4;
typedef struct { u16 mask; u8 pad[8]; } Mk;
extern Wlk D_02217344;
extern Rect4 D_022174D4;
extern Mk D_022174DC[];
extern u16 D_02217354[];
extern u32 sub_02080abc(void);
extern void func_0203E8EC(s32, s16);
extern u32 sub_021fefec(u16, s32, s32, s32);
extern u8 *sub_021ffdcc(void);

void func_ov00_022041A8(u8 *p)
{
    Map *m;
    s32 x, y;
    u32 w, h, tx, ty;
    s16 i;
    s32 ok;
    u16 mk;
    u32 t;
    m = D_02217344.map;
    if (m == 0) {
        return;
    }
    x = *(s16 *)(p + 2);
    y = *(s16 *)(p + 6);
    if (x < 0 || y < 0) {
        return;
    }
    tx = x >> 3;
    ty = y >> 3;
    w = m->w;
    h = m->h;
    if (tx >= w) {
        return;
    }
    if (ty >= h) {
        return;
    }
    tx = x >> 3;
    if (D_02217344.flag != 0 && (*(u32 *)(p + 0x24) & 0xf0) == 0x10) {
        Rect4 *r = &D_022174D4;
        i = 0;
        do {
            if ((s32)tx >= r->x0 && (s32)tx <= r->x1 && (s32)ty >= r->y0 && (s32)ty <= r->y1) {
                mk = D_022174DC[i].mask;
                ok = 0;
                if ((mk & 0xf) != 0 && (*(u8 *)(p + 0xa0) & mk) != 0) {
                    if ((mk & 0x10) != 0) {
                        if ((sub_02080abc() & 1) != 0) {
                            ok = 1;
                        }
                    } else {
                        ok = 1;
                    }
                } else {
                    if (mk == 0) {
                        ok = 1;
                    } else if (mk == 0x10 && (sub_02080abc() & 1) != 0) {
                        ok = 1;
                    }
                }
                if (ok != 0 && D_02217344.cur != i) {
                    func_0203E8EC(0xffff800a, i);
                    D_02217344.cur = i;
                }
                break;
            }
            i = i + 1;
            r = (Rect4 *)((u8 *)r + 10);
        } while (i < 0x20);
        if (i == 0x20) {
            D_02217344.cur = 0xffff;
        }
    }
    if (*(s16 *)(p + 0x7a) < 8) {
        *(s16 *)(p + 0x8e) = 0;
        return;
    }
    *(s16 *)(p + 0x8e) = *(s16 *)(p + 0x8e) + 1;
    if (*(s16 *)(p + 0x8e) % 8 != 0) {
        return;
    }
    if (*(s16 *)(p + 0x8e) >= 8) {
        *(s16 *)(p + 0x8e) = 0;
    }
    t = *((u8 *)D_02217344.map + tx + ty * w + 8);
    if (D_02217354[t] == 0xffff) {
        return;
    }
    switch (*(u16 *)(*(s32 *)(p + 0x94) + 8)) {
    case 0: {
        u8 *q;
        sub_021fefec(D_02217354[t], x, y, t);
        q = sub_021ffdcc();
        *(s16 *)(q + 0x3a) = 0x60;
        *(s16 *)(q + 0x32) = *(s16 *)(p + 0x7a);
        break;
    }
    case 1: {
        u8 *q;
        sub_021fefec(D_02217354[t] + 1, x, y, t);
        q = sub_021ffdcc();
        *(s16 *)(q + 0x3a) = 0x60;
        *(s16 *)(q + 0x32) = *(s16 *)(p + 0x7a);
        break;
    }
    case 2:
        break;
    }
}
