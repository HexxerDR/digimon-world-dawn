#include "types.h"

/* ov04_021FB1F0: copy the value after a key in a command string, up to the delimiter (key[0]) or NUL. */
extern u8 data_0212CA30[];
extern u8 data_0212CAE8[];
extern u8 data_0212CA40[];
extern u8 data_0212CA4C[];
extern u8 data_0212CAF8[];

void sub_02019ad4(void *, void *, s32, s32);
void *sub_0201de44(void *, void *);
u32 sub_0201db5c(u8 *p);

u32 func_arm9_020BCBAC(u8 *command, u8 *key, u8 *value, s32 len)
{
    s8 delimiter;
    u8 *found;
    s32 i;
    s8 c;

    if (command == 0) {
        sub_02019ad4(data_0212CAE8, data_0212CA30, 0, 0x10d);
    }
    if (key == 0) {
        sub_02019ad4(data_0212CA40, data_0212CA30, 0, 0x10e);
    }
    if (value == 0) {
        sub_02019ad4(data_0212CA4C, data_0212CA30, 0, 0x10f);
    }
    if (len <= 0) {
        sub_02019ad4(data_0212CAF8, data_0212CA30, 0, 0x110);
    }
    delimiter = key[0];
    found = sub_0201de44(command, key);
    if (found == 0) {
        return 0;
    }
    found += sub_0201db5c(key);
    i = 0;
    while (i < len - 1 && (c = found[i]) != 0 && c != delimiter) {
        value[i] = c;
        i++;
    }
    value[i] = 0;
    return 1;
}
