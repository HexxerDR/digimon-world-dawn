#include "types.h"

typedef struct {
    void *s0;
    s32 s1;
    s32 s2;
    void *s3;
    void *s4;
    s32 s5;
    u8 s6;
    u8 s6pad[3];
} Ov03Ctx;

extern Ov03Ctx data_0225088C;
extern void *data_02253A74;
extern s32 data_02253A7C;
extern void func_022341B4(void);

void *sub_0224bb48(s32, s32);
s32 sub_022340ac(s32, s32);
s32 sub_02233a78(void);
void sub_02249d80(void *, Ov03Ctx *);
s32 sub_02249b80(void);
void sub_02006fdc(void);
s32 sub_0224cd08(s32, void *, s32, s32);

void func_ov03_02234518(s32 arg)
{
    Ov03Ctx local;
    s32 r;

    data_02253A74 = sub_0224bb48(0x1e2a4, 0x20);
    *(s32 *)((u8 *)data_02253A74 + 0x1e000 + 0x298) = arg;
    *(u8 *)((u8 *)data_02253A74 + 0x1e000 + 0x2a0) = 0;
    *(u8 *)((u8 *)data_02253A74 + 0x1e000 + 0x2a1) = 0;

    local = data_0225088C;
    local.s1 = sub_022340ac(data_02253A7C, 0);
    local.s2 = sub_022340ac(data_02253A7C, 1);
    local.s6 = (u8)(sub_02233a78() + 0x31);

    sub_02249d80(data_02253A74, &local);
    if (sub_02249b80() == 0) {
        sub_02006fdc();
    }
    r = sub_0224cd08(0, (void *)func_022341B4, 0, 0x78);
    *(s32 *)((u8 *)data_02253A74 + 0x1e000 + 0x29c) = r;
}
