#include "types.h"
#include "ov02_b.h"

typedef struct Slot022411F4 {
    s8 id;              /* 0x00: 0xFF = free, bit 7 = hidden, low 7 = unit */
    u8 timer;           /* 0x01 */
    u8 unk2;
    u8 unk3;
    Split32 x;    /* 0x04 */
    Split32 y;    /* 0x08 */
    u8 unkC[4];
    Split32 objX; /* 0x10 */
    Split32 objY; /* 0x14 */
    s8 unk18;
    u8 unk19[3];
    u32 unk1C;
    u32 unk20;
} Slot022411F4;
u16 func_0205A34C(s32 a);
void func_02059E9C(s32 a, s16 x, s16 y);
void func_0205A134(s32 a, s32 b, Split32 c, Split32 d, s32 e, s32 f);
void func_02058F78(s32 a, s32 b, Split32 c, Split32 d, s32 e, s32 f);
u8 func_020820CC(s32 a);

void func_ov02_022411F4(void) {
    Split32 a1;
    u16 obj;
    Split32 b1;
    s32 u;
    BOOL flag;
    Slot022411F4 *e;
    s32 j;
    s32 k;
    Split32 *tgt;
    s32 i;
    Split32 b3;
    s8 roll;
    Split32 a3;

    flag = 0;
    i = 0;
    e = (Slot022411F4 *)&g_Battle->unk6D68[0];
    do {
        if (e->id != -1) {
            u = (s8)(e->id & ~0x80);
            if (u <= 5) {
                obj = func_0205A34C(u);
            } else {
                obj = u + 0x8A;
                j = 0;
                k = 6;
                {
                    s8 *q = &g_Battle->units[6].unk0;
                    do {
                        if (*q != -1) {
                            if (*q == u) {
                                tgt = func_021FD930(j, 0);
                                break;
                            }
                            j = (u8)(j + 1);
                        }
                        k++;
                        q += 0xD8;
                    } while (k <= 11);
                }
            }
            e->timer--;
            if (e->timer & 1) {
                if (u <= 5) {
                    s8 r;
                    do {
                        r = func_020820CC(4);
                    } while (e->unk18 == r);
                    b1.w = 0;
                    a1.w = 0;
                    a1.h.hi = r;
                    e->unk2 = r;
                    func_0205A134(0, u, a1, b1, 1, 0);
                } else {
                    if (!flag) {
                        do {
                            roll = func_020820CC(4);
                        } while (e->unk18 == roll);
                        if (g_Battle->unk5755 == 1) {
                            flag = 1;
                        }
                    }
                    e->unk18 = roll;
                    b3.w = 0;
                    a3.w = 0;
                    if (tgt != NULL) {
                        tgt->h.hi += roll;
                    }
                    if ((e->id & 0x80) == 0) {
                        a3.h.hi = roll;
                        func_02058F78(0, obj, a3, b3, 1, 0);
                        func_0205A134(0, u, a3, b3, 1, 0);
                    }
                }
            } else {
                if (u <= 5) {
                    func_02059E9C(u, (u16)e->x.h.hi, (u16)e->y.h.hi);
                } else {
                    if (tgt != NULL) {
                        tgt->w = e->unk1C;
                        (tgt + 1)->w = e->unk20;
                    }
                    if ((e->id & 0x80) == 0) {
                        func_02058F3C(obj, (u16)e->objX.h.hi, (u16)e->objY.h.hi);
                        func_0205A34C(u);
                        func_02059E9C(u, (u16)e->x.h.hi, (u16)e->y.h.hi);
                    }
                }
            }
            if (e->timer == 0) {
                e->id = -1;
            }
        }
        i++;
        e++;
    } while (i < 12);
}
