#include "types.h"
#include "ov02_a.h"

typedef struct Rect4 {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
} Rect4;

typedef struct RectTbl {
    u8 unk0[0x10];
    Rect4 r[4];     /* 0x10 */
} RectTbl;

extern RectTbl data_02254640;

void func_0204FF5C(u8 id, s32 b, Rect4 r, s32 d, s32 e);
u32 func_02080ABC(void);
s32 func_0202B828(s32 a);

/* 0x0223ADE8: switch the two fade sprites to the rect set for `mode` (0 or 1) and poll the buttons */
void func_ov02_0223ADE8(s32 mode) {
    Battle *battle;
    u8 v;

    switch (mode) {
    case 0:
        if (mode != g_Battle->unk6C93) {
            func_0204FF5C(g_Battle->fades[0].id, 0, data_02254640.r[1], 0, 0);
            func_0204FF5C(g_Battle->fades[1].id, 0, data_02254640.r[2], 0, 0);
            func_0204FF40(g_Battle->fades[0].id);
            func_0204FF40(g_Battle->fades[1].id);
            g_Battle->unk6C93 = mode;
        }
        break;
    case 1:
        if (mode != g_Battle->unk6C93) {
            func_0204FF5C(g_Battle->fades[0].id, 0, data_02254640.r[0], 0, 0);
            func_0204FF5C(g_Battle->fades[1].id, 0, data_02254640.r[3], 0, 0);
            func_0204FF40(g_Battle->fades[0].id);
            func_0204FF40(g_Battle->fades[1].id);
            g_Battle->unk6C93 = mode;
        }
        break;
    }
    if (func_02080ABC() & 2) {
        g_Battle->unk6C92 = 2;
    }
    if ((func_02080ABC() & 0x201) == 0 && func_0202B828(g_Battle->unk6C88) == 0) {
        return;
    }
    battle = g_Battle;
    if (battle->unk6C93 == 0) {
        v = 1;
    } else {
        v = 2;
    }
    battle->unk6C92 = v;
}
