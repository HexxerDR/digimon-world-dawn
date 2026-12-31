#include "types.h"

// name in pokediamond's asm: ov13_0222D74C (template DWCUtilAddressSettings_HandleInput, shape 0.77, used as a guide)

s32 sub_0223e20c(void);
void sub_0223e08c(s32);
s32 sub_0224bf18(s32);
s32 sub_0224bef4(s32);
s32 sub_0224bed0(s32);
void sub_0223c5b8(s32);
void sub_02244d90(s32);
s32 sub_0224cd08(s32, void *, s32, s32);
void sub_02233b00(void *);

extern u8 *data_02253AF4;
extern u8 data_02253AE4;
extern u16 data_02253AF0;
extern u8 data_0223CB80[];
extern u8 data_0223CC2C[];
extern u8 data_0223DD00[];

void func_ov03_0223E290(void)
{
    if (((s32 *)data_02253AF4)[0x38 / 4] != 0) {
        return;
    }
    if (data_02253AF4[0x45] != 0) {
        return;
    }
    if (sub_0223e20c() != 0) {
        return;
    }

    if (sub_0224bf18(1)) {
        sub_0223e08c(data_02253AE4);
        return;
    }
    if (sub_0224bf18(2)) {
        sub_02244d90(7);
        data_02253AF4[0x40] = 0xd;
        sub_02233b00(data_0223DD00);
        return;
    }

    if (sub_0224bef4(0x200)) {
        if (data_02253AF0 == 0x91) {
            if (!data_02253AF4[0x47]) {
                sub_02244d90(9);
                data_02253AF4[0x47] = 1;
            }
            return;
        }
        sub_02244d90(0x13);
        ((s32 *)data_02253AF4)[0x38 / 4] = sub_0224cd08(0, data_0223CB80, 0, 0x78);
        return;
    }
    if (sub_0224bed0(0x200)) {
        data_02253AF4[0x47] = 0;
        return;
    }

    if (sub_0224bef4(0x100)) {
        if (data_02253AF0 == 0) {
            if (!data_02253AF4[0x47]) {
                sub_02244d90(9);
                data_02253AF4[0x47] = 1;
            }
            return;
        }
        sub_02244d90(0x13);
        ((s32 *)data_02253AF4)[0x38 / 4] = sub_0224cd08(0, data_0223CC2C, 0, 0x78);
        return;
    }
    if (sub_0224bed0(0x100)) {
        data_02253AF4[0x47] = 0;
        return;
    }

    if (sub_0224bef4(0x40)) {
        sub_0223c5b8(1);
        return;
    }
    if (sub_0224bed0(0x40)) {
        data_02253AF4[0x47] = 0;
        return;
    }
    if (sub_0224bef4(0x80)) {
        sub_0223c5b8(3);
        return;
    }
    if (sub_0224bed0(0x80)) {
        data_02253AF4[0x47] = 0;
        return;
    }
    if (sub_0224bef4(0x20)) {
        sub_0223c5b8(0);
        return;
    }
    if (sub_0224bef4(0x10)) {
        sub_0223c5b8(2);
    }
}
