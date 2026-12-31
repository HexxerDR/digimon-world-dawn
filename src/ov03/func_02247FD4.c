#include "types.h"
#include "ov03_hb.h"

extern s32 sub_02247f50(void);
extern u8 *data_02253B88;

s32 func_ov03_02247FD4(void)
{
    *(s32 *)(data_02253B88 + 0x12a4) = 0;
    *(s32 *)(data_02253B88 + 0x12a0) = 0;
    *(s32 *)(data_02253B88 + 0x48) = 0;
    *(u16 *)(data_02253B88 + 0x50) = 0;
    *(u16 *)(data_02253B88 + 0x52) = 1;
    *(s32 *)(data_02253B88 + 0x54) = 0;
    *(s32 *)(data_02253B88) = 0;
    *(u16 *)(data_02253B88 + 4) = 0;
    *(s32 *)(data_02253B88 + 0x4c) = 0;
    return sub_02247f50() != 0;
}
