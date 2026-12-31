#include "types.h"

extern u8 data_02253ACC;
extern u16 data_02253AD0;
extern u8 data_02238EF8[];
extern u8 *data_02253AD4;

void sub_02244d90(s32);
s32 sub_0224cd08(s32, void *, s32, s32);
void sub_02238b00(s32);
void sub_02239298(void);
void sub_02243a88(s32);
void sub_02238d8c(void);

void func_ov03_02238C28(s32 arg)
{
    s32 flag = 1;
    s32 s = data_02253ACC;

    switch (s) {
    case 0:
        if (arg == 1) {
            if (data_02253AD0 == 0) {
                data_02253ACC = 4;
                goto end;
            }
            sub_02244d90(0x13);
            *(s32 *)(data_02253AD4 + 0x38) = sub_0224cd08(0, data_02238EF8, 0, 0x78);
            return;
        }
        if (data_02253AD4[0x51] > 1) {
            data_02253ACC = (u8)(s + 1);
        } else {
            flag = 0;
        }
        goto end;
    case 1:
    case 2:
        if (arg == 1) {
            data_02253ACC = (u8)(s - 1);
            goto end;
        }
        if ((s32)data_02253AD4[0x51] > s + 1) {
            data_02253ACC = (u8)(s + 1);
        } else {
            flag = 0;
        }
        goto end;
    case 3:
        if (arg == 1) {
            data_02253ACC = (u8)(s - 1);
            goto end;
        }
        sub_02238b00(arg);
        return;
    case 4:
        if (arg == 1) {
            flag = 0;
            goto end;
        }
        data_02253AD0 = 0;
        data_02253ACC = 0;
        sub_02239298();
        sub_02243a88(0);
        goto end;
    default:
        goto end;
    }

end:
    if (flag == 0) {
        if (data_02253AD4[0x59] != 0) {
            return;
        }
        sub_02244d90(9);
        data_02253AD4[0x59] = 1;
        return;
    }
    sub_02244d90(8);
    sub_02238d8c();
}
