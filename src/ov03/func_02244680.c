#include "types.h"
#include "ov03_hb.h"

extern u8 *data_02253B50;
extern void sub_02007528(u8 *, s32, s32);
extern void sub_020075bc(void *, void *, s32);
extern s32 sub_020a9688(void *);
extern void sub_022441dc(s32);

typedef struct { u8 b[0xf0]; } B0224468;

void func_ov03_02244680(void)
{
    u8 *r5;
    u8 *r4;

    r5 = data_02253B50 + 0x400;
    r4 = data_02253B50 + (r5[0xf4] << 8);
    *(B0224468 *)r4 = *(B0224468 *)r5;
    if (r5[0xf5] != 0) {
        sub_02007528(r4 + 0xc0, 0, 4);
        sub_02007528(r4 + 0xc4, 0, 4);
        r4[0xd0] = 0;
    } else {
        sub_020075bc(r5 + 0xc0, r4 + 0xc0, 4);
        sub_020075bc(r5 + 0xc4, r4 + 0xc4, 4);
        r4[0xd0] = sub_020a9688(r5 + 0xf0);
    }
    if (r5[0xf6] != 0) {
        sub_02007528(r4 + 0xc8, 0, 8);
    } else {
        sub_020075bc(r5 + 0xc8, r4 + 0xc8, 8);
    }
    sub_022441dc(r5[0xf4]);
}
