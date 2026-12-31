#include "types.h"
#include "ov02_a.h"
#include "nitro_hwreg.h"

#define REG_DB_BG2CNT (reg_G2S_DB_BG0CNT)

typedef struct CameraView {
    u8 unk0[0x10];
    u16 unk10;   /* 0x10 */
    u8 unk12[2];
    u16 unk14;   /* 0x14 */
} CameraView;

extern CameraView data_0218A870;

void func_ov02_02250690(void);
void func_ov02_0225072C(s32 a, s32 b, s32 c);

/* 0x02229310: battle screen setup */
void func_ov02_02229310(void) {
    func_ov02_02250690();
    func_021FC2A8();
    func_021FC63C(0, -1);
    func_021FC63C(-1, 0x280);
    func_ov02_0225072C(func_0205489C(), 0x87, 0x3C);
    func_021FA900();
    func_021FFBB4();
    func_021FEFCC();
    func_0205FAF0();
    func_02081CDC();
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x4618;
    func_0204EDBC(2, 1, 10);
    func_0204EDBC(1, 2, 0x10);
    func_0204EDBC(4, 3, 0x10);
    func_0204EDBC(5, 4, 0x10);
    func_0204EF08(2, 5, 0xC);
    func_0204EF08(1, 6, 0xE);
    func_0204EF08(4, 7, 0xE);
    func_0204EF08(5, 8, 0xE);
    func_0204EF08(1, 9, 0x10);
    func_0204EF08(4, 10, 0x10);
    func_0204EF08(5, 11, 0x10);
    g_Battle->unk4860 = data_0218A870.unk10 * 8 - 0x100;
    g_Battle->unk4862 = data_0218A870.unk14 * 8 - 0xC0;
    g_Battle->unk485E = 3;
    g_Battle->unk485F = 1;
}
