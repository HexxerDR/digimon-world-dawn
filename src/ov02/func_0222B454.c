#include "types.h"
#include "ov02_a.h"

typedef struct XYPair {
    s16 x;
    s16 y;
} XYPair;

extern XYPair data_0225458C[];
extern XYPair data_022545A0[];
extern u16 data_0225454C[];

void func_ov02_0222EE58(void);
void func_ov02_0222DCE0(u8 idx, s16 x, s16 y);
u16 func_02030700(s32 species);
void func_02059074(s32 id, s32 b);

/* 0x0222B454: place the battle-select screen sprites (column cursors, enemy icons, fixed labels) */
void func_ov02_0222B454(void) {
    u8 n;
    s32 i;
    s32 k;
    u8 col;
    BattleFighter *f;

    func_ov02_0222EE58();
    for (i = 0; i < 5; i++) {
        func_ov02_0222DCE0(i, data_0225458C[i].x, data_0225458C[i].y);
    }
    func_02058B9C(0x3C, 8, 0x80, 0xF, 0, 0x80);
    func_02058EB8(0x80);
    n = 0;
    f = &g_Battle->fighters[6];
    for (i = 6; i < 12; i++, f++) {
        if (f->slot != -1) {
            for (k = 0; k < 5; k++) {
                if (f->posMask == (0x10 >> k)) {
                    col = k;
                    break;
                }
            }
            if (g_Battle->unk6C98 & (1 << n)) {
                func_02058B9C(func_02030700(f->core.species), data_022545A0[col].x - 8, data_022545A0[col].y,
                              i - 6, 0, i + 0x8A);
                func_02058EB8(i + 0x8A);
                if ((i - 6) & 1) {
                    func_02059074(i + 0x8A, 1);
                }
            }
            n++;
        }
    }
    func_02058B9C(0x18B, 0x78, 0x30, 5, 0, 0x9B);
    func_02058B9C(0x18C, 0xBC, 0x30, 5, 0, 0x9C);
    func_02058B9C(0x18D, 0x78, 0x40, 5, 0, 0x9D);
    func_02058B9C(0x91, 0xBA, 0x40, 5, 0, 0x9E);
    for (i = 0; i < 8; i++) {
        func_02058B9C(data_0225454C[i], 0xE0, 0x40, 6, 0, i + 0x9F);
    }
    func_02058B9C(0x201, 0x78, 0x10, 4, 0, 0xA7);
    g_Battle->unk486F = 0;
}
