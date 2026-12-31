#include "types.h"

extern void sub_020C6408(u8 *);
extern void sub_020C6328(u8 *, u8 *);
extern void sub_020C6560(u8 *);
extern u8 data_021F7640[];
extern u8 *data_021F6D9C;

void func_arm9_020C6450(u8 *p) {
    if (((s32)(*(u32 *)(p + 0x110) << 31) >> 31) == 0) {
        return;
    }
    sub_020C6408(p);
    ((void (*)(u8 *))*(u32 *)(p + 0x164))(p);
    sub_020C6328(data_021F7640, p);
    if (data_021F6D9C != NULL) {
        sub_020C6328(data_021F6D9C + 0x4e0, p);
    }
    sub_020C6560(p);
}
