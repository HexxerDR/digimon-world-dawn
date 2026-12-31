#include "types.h"
#include "ov01_w.h"
typedef struct { u32 w[8]; } Blk;
extern Blk DAT_02227D1C[8];
extern Blk DAT_02227C1C[8];
extern u8 DAT_02227C14[];

void func_ov01_021FFBB4(void)
{
    __clear(DAT_02227D1C, sizeof(DAT_02227D1C));
    __clear(DAT_02227C1C, sizeof(DAT_02227C1C));
    *(u32 *)(DAT_02227C14 + 4) = 0;
    *(u32 *)DAT_02227C14 = 0;
}
