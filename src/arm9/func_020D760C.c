#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x38];
    s32 w38;
} O020D760C;

extern void sub_020e731c(s32, s32);
extern void sub_020e73b0(void);

void func_arm9_020D760C(O020D760C *o)
{
    switch (o->w38) {
    case 0:
        sub_020e731c(1, 3);
        return;
    case 1:
        sub_020e731c(1, 4);
        return;
    case 2:
        sub_020e731c(1, 5);
        return;
    case 3:
        sub_020e731c(1, 6);
        return;
    case 4:
        sub_020e731c(1, 7);
        return;
    case 5:
        sub_020e73b0();
        return;
    }
}
