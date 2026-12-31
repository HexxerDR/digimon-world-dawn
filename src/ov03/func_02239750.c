#include "types.h"

/* sibling of func_ov03_0223DD28 (same switch over sub_02243a94, different state block) */

typedef struct Ov03Lt14State {
    u8 pad0[0x38];
    s32 w38;
    u8 pad3c[4];
    u16 h40;
    u8 pad42[0xf];
    u8 b51;
    u8 pad52;
    u8 b53;
    u8 pad54;
    u8 b55;
    u8 pad56;
    u8 b57;
    u8 b58;
} Ov03Lt14State;

extern u8 *data_02253AD4;
extern u16 data_02253AD0;
extern u8 data_02238EF8[];
extern u8 data_02238E58[];

s32 sub_02243a94(void);
s32 sub_02243aa8(void);
void sub_0222f7c8(void);
void sub_0222f7e0(void);
void sub_0222fd60(void);
void sub_02239298(void);
void sub_02238d8c(void);
void sub_02244d90(s32);
s32 sub_02000d98(s32, s32);
s32 sub_02000d40(s32, s32);
s32 sub_0224cd08(s32, void *, s32, s32);

#define OBJ ((Ov03Lt14State *)data_02253AD4)

void func_ov03_02239750(void)
{
    s32 r;

    if (OBJ->w38 != 0) {
        return;
    }
    if (OBJ->b55 != 0) {
        OBJ->b55--;
    }

    switch (sub_02243a94()) {
    case 1:
        OBJ->b57 = 1;
        sub_0222f7c8();
        return;
    case 2:
        if (OBJ->b55 != 0) {
            return;
        }
        sub_0222fd60();
        data_02253AD0 = (u16)sub_02000d98(sub_02243aa8() * OBJ->h40, OBJ->b53);
        sub_02239298();
        OBJ->b55 = 4;
        return;
    case 3:
        OBJ->b57 = 0;
        sub_0222f7e0();
        data_02253AD0 = (u16)sub_02000d98(sub_02243aa8() * OBJ->h40, OBJ->b53);
        sub_02244d90(0x13);
        sub_02239298();
        r = sub_02000d40(data_02253AD0, 0x1c);
        if (r == 0) {
            sub_02238d8c();
            return;
        }
        if (r < 0xe) {
            OBJ->w38 = sub_0224cd08(0, data_02238EF8, 0, 0x78);
        } else {
            OBJ->w38 = sub_0224cd08(0, data_02238E58, 0, 0x78);
        }
        return;
    case 4:
        if (data_02253AD0 == 0) {
            if (OBJ->b58 != 0) {
                return;
            }
            sub_02244d90(9);
            OBJ->b58 = 1;
            return;
        }
        sub_02244d90(0x13);
        OBJ->w38 = sub_0224cd08(0, data_02238EF8, 0, 0x78);
        return;
    case 6:
        if (OBJ->b51 <= 4 || data_02253AD0 == OBJ->h40) {
            if (OBJ->b58 != 0) {
                return;
            }
            sub_02244d90(9);
            OBJ->b58 = 1;
            return;
        }
        sub_02244d90(0x13);
        OBJ->w38 = sub_0224cd08(0, data_02238E58, 0, 0x78);
        return;
    case 5:
    case 7:
        OBJ->b58 = 0;
        return;
    default:
        return;
    }
}
