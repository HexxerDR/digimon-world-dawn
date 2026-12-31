#include "types.h"

extern u8 data_021EE200[];

void *sub_0208246c(void);

void func_arm9_020822C8(void)
{
    s32 *q;

    *(u16 *)data_021EE200 = 0;
    q = (s32 *)((s32 *)sub_0208246c())[2];
    *(s32 *)(data_021EE200 + 4) = (s32)q;
    if (q[2] != 0) {
        do {
            *(u16 *)data_021EE200 = *(u16 *)data_021EE200 + 1;
            q = (s32 *)q[2];
            *(s32 *)(data_021EE200 + 4) = (s32)q;
        } while (q[2] != 0);
    }
}
