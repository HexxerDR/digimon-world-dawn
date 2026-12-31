#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x48];
    s16 h48;
    s16 h4a;
    s16 h4c;
    s16 h4e;
    u8 pad50[2];
    s16 h52;
    u8 pad54[0x1c];
    s16 h70;
    u8 pad72[4];
    s16 h76;
    s32 w78[9];
} Obj020326C0;

typedef struct {
    u32 kind;
    s32 val;
} Cond020326C0;

extern s32 sub_0205ef5c(u16);
extern s32 sub_02030574(s32);
extern s32 sub_020330f0(s32);
extern void sub_02033f00(s32 *, s32, s32);

u8 func_arm9_020326C0(Obj020326C0 *p, Cond020326C0 *q, s32 a, s32 b)
{
    s32 i;
    u32 sum;
    s32 t;

    if (q == 0) {
        return 0;
    }
    switch (q->kind) {
    case 0:
        return 1;
    case 1:
        return p->h76 >= q->val;
    case 2:
        return p->w78[2] >= q->val;
    case 3:
        return p->w78[3] >= q->val;
    case 4:
        return p->w78[6] >= q->val;
    case 5:
        return p->w78[4] >= q->val;
    case 6:
        return p->w78[7] >= q->val;
    case 7:
        return p->w78[5] >= q->val;
    case 8:
        return p->w78[1] >= q->val;
    case 9:
        return p->w78[0] >= q->val;
    case 10:
        sum = 0;
        i = 0;
        do {
            sum = sum + p->w78[i];
            i = i + 1;
        } while (i < 9);
        return sum >= (u32)q->val;
    case 0xb:
        return p->h48 >= q->val;
    case 0xc:
        return p->h4a >= q->val;
    case 0xe:
        return p->h4c >= q->val;
    case 0xf:
        return p->h52 >= q->val;
    case 0x10:
        return 1;
    case 0x11:
        return 1;
    case 0x12:
        return p->h70 >= q->val;
    case 0x13:
        return p->h70 <= q->val;
    case 0x14:
        return sub_0205ef5c(q->val) != 0;
    case 0x15:
        return sub_02030574(q->val) > 0;
    case 0x16:
        return sub_020330f0(q->val) != 0;
    case 0x17:
        return 1;
    case 0x18:
        sub_02033f00(&t, 0, 0);
        return q->val <= t;
    case 0xd:
        return p->h4e >= q->val;
    default:
        return 0;
    }
}
