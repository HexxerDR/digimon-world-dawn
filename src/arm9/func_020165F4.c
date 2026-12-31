#include "types.h"

typedef struct Lt01Obj_020165F4 {
    u8 pad0[0x526];
    u16 f526;
    u8 pad1[0x5e4 - 0x528];
    u32 f5e4;
} Lt01Obj_020165F4;

extern Lt01Obj_020165F4 *data_02133DF8;
extern u8 data_0201667C[];

s32 sub_02006b84(void);
void sub_02006b98(s32);
s32 sub_02018440(void);
void sub_02018230(u8 *);
s32 sub_02016688(void);

// name in newer-version C: unknown (one-shot setup flag at +0x526; returns 1 unless the first-time path runs)
s32 func_arm9_020165F4(void)
{
    s32 r5 = 1;
    s32 r4 = sub_02006b84();
    if (data_02133DF8->f526 == 0) {
        data_02133DF8->f5e4 = 0;
        data_02133DF8->f526 = 1;
        if (sub_02018440() != 0) {
            sub_02018230(data_0201667C);
            r5 = 0;
        } else {
            r5 = sub_02016688();
        }
    }
    sub_02006b98(r4);
    return r5;
}
