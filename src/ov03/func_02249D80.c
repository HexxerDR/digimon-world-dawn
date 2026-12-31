#include "types.h"

extern u8 *data_02253B8C;

void sub_02247a54(void *);
void sub_02249100(void);
void sub_02006490(void);
void sub_020a9810(void *);
u8 *sub_02244440(void);

void func_ov03_02249D80(u8 *a0, u8 *a1)
{
    data_02253B8C = a0;
    sub_02247a54(a0 + 0xb00);
    *(u16 *)(data_02253B8C + 0x600 + 0x48) = 0;
    *(u16 *)(data_02253B8C + 0x600 + 0x4a) = 0;
    data_02253B8C[0xa90] = 1;
    data_02253B8C[0xa91] = 1;
    *(s32 *)(data_02253B8C + 0xa9c) = 0;
    sub_02249100();
    *(s32 *)(data_02253B8C + 0xab4) = ((s32 *)a1)[0];
    *(s32 *)(data_02253B8C + 0xab8) = ((s32 *)a1)[1];
    *(s32 *)(data_02253B8C + 0xabc) = ((s32 *)a1)[2];
    *(s32 *)(data_02253B8C + 0xac0) = ((s32 *)a1)[3];
    *(s32 *)(data_02253B8C + 0xac4) = ((s32 *)a1)[4];
    *(s32 *)(data_02253B8C + 0xac8) = ((s32 *)a1)[5];
    data_02253B8C[0xa92] = a1[0x18];
    data_02253B8C[0xacc] = 2;
    sub_02006490();
    sub_020a9810(data_02253B8C + 0x64c);
    sub_02006490();
    *(s32 *)(data_02253B8C + 0xaa4) = (s32)sub_02244440();
}
