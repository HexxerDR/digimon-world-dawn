#include "types.h"

/* template: DWCUtilAddressSettings_HandleScrollbar (shape 0.78, scenesetlist.c) - same switch on scrollbar state */

typedef struct Ov03Lt14Dd28 {
    u8 pad0[0x38];
    s32 w38;
    u8 pad3c[5];
    u8 b41;
    u8 pad42[3];
    u8 b45;
    u8 b46;
} Ov03Lt14Dd28;

extern u8 *data_02253AF4;
extern u16 data_02253AF0;
extern u8 data_0223CC2C[];
extern u8 data_0223CB80[];

s32 sub_02243a94(void);
s32 sub_02243aa8(void);
void sub_0222fd60(void);
void sub_0223d8d0(void);
void sub_0223c938(void);
void sub_02244d90(s32);
s32 sub_02000d40(s32, s32);
s32 sub_0224cd08(s32, void *, s32, s32);

#define OBJ ((Ov03Lt14Dd28 *)data_02253AF4)

void func_ov03_0223DD28(void)
{
    s32 r;

    if (OBJ->w38 != 0) {
        return;
    }
    if (OBJ->b41 != 0) {
        OBJ->b41--;
    }

    switch (sub_02243a94()) {
    case 1:
        OBJ->b45 = 1;
        return;
    case 2:
        if (OBJ->b41 != 0) {
            return;
        }
        sub_0222fd60();
        data_02253AF0 = (u16)((sub_02243aa8() * 0x91) / 55);
        sub_0223d8d0();
        OBJ->b41 = 4;
        return;
    case 3:
        OBJ->b45 = 0;
        data_02253AF0 = (u16)((sub_02243aa8() * 0x91) / 55);
        sub_02244d90(0x13);
        sub_0223d8d0();
        r = sub_02000d40(data_02253AF0, 0x1d);
        if (r == 0) {
            sub_0223c938();
            return;
        }
        if (r < 0x10) {
            OBJ->w38 = sub_0224cd08(0, data_0223CC2C, 0, 0x78);
        } else {
            OBJ->w38 = sub_0224cd08(0, data_0223CB80, 0, 0x78);
        }
        return;
    case 4:
        if (data_02253AF0 == 0) {
            if (OBJ->b46 != 0) {
                return;
            }
            sub_02244d90(9);
            OBJ->b46 = 1;
            return;
        }
        sub_02244d90(0x13);
        OBJ->w38 = sub_0224cd08(0, data_0223CC2C, 0, 0x78);
        return;
    case 6:
        if (data_02253AF0 == 0x91) {
            if (OBJ->b46 != 0) {
                return;
            }
            sub_02244d90(9);
            OBJ->b46 = 1;
            return;
        }
        sub_02244d90(0x13);
        OBJ->w38 = sub_0224cd08(0, data_0223CB80, 0, 0x78);
        return;
    case 5:
    case 7:
        OBJ->b46 = 0;
        return;
    default:
        return;
    }
}
