#include "types.h"

extern s32 data_02134984[];
extern void sub_02029E30(void);
extern void sub_0202A0E8(void);

void func_arm9_02029994(void) {
    s32 v = data_02134984[0];
    if (v <= 2) {
        return;
    }
    switch (v) {
    case 3:
        sub_02029E30();
        return;
    case 4:
        sub_0202A0E8();
        return;
    default:
        data_02134984[0] = -1;
        data_02134984[1] = 11;
        return;
    }
}
