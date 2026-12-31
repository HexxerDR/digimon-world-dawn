#include "types.h"

extern u8 *data_02253B54;
extern u8 data_022510C4[];
extern u8 data_02244D20[];

void *sub_0224bb48(s32, s32);
void *sub_02249f1c(s32, void *, s32);
void sub_020c2a5c(void);
void sub_020c4018(void *, void *);
void sub_020c5538(s32);
void sub_020c33e4(void *);
s32 sub_0224cd08(s32, void *, s32, s32);

void func_ov03_02244DE4(void)
{
    s32 loc;

    data_02253B54 = sub_0224bb48(0x9c, 4);
    *(s32 *)(data_02253B54 + 0x94) = (s32)sub_02249f1c((s32)data_022510C4, &loc, 0x20);
    sub_020c2a5c();
    sub_020c4018(data_02253B54, *(void **)(data_02253B54 + 0x94));
    sub_020c5538(0);
    sub_020c33e4(data_02253B54 + 0x90);
    *(s32 *)(data_02253B54 + 0x98) = sub_0224cd08(0, data_02244D20, 0, 0xc8);
}
