#include "types.h"

/* GameSpy gpiProcessOperation (gpiOperation.c, older version) */

void sub_02019ad4(void *, void *, s32, s32);
s32 sub_020b52f0(void *, s32 *, const char *);
s32 sub_020ba0cc(void *, s32 *, const char *);
s32 sub_020b7878(void *, s32 *, const char *);
s32 sub_020bc7a4(void *, s32 *, const char *);
void sub_020bcd8c(void *, void *, s32);

extern u8 data_0212C278[];
extern u8 data_0212C2C0[];
extern u8 data_0212C2C4[];

s32 func_arm9_020B850C(void *connection, s32 *operation, const char *input) {
    int result = 0;

    switch (operation[0]) {
    case 0:
        result = sub_020b52f0(connection, operation, input);
        break;
    case 1:
        result = sub_020ba0cc(connection, operation, input);
        break;
    case 2:
        result = sub_020b7878(connection, operation, input);
        break;
    case 4:
        result = sub_020bc7a4(connection, operation, input);
        break;
    default:
        sub_020bcd8c(connection, data_0212C278, operation[0]);
        sub_02019ad4(data_0212C2C0, data_0212C2C4, 0, 0x146);
        break;
    }
    if (result != 0) {
        operation[7] = result;
    }
    return result;
}
