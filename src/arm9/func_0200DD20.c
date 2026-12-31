#include "types.h"

/* PMi_SendSleepStart; both flags are volatile in the SDK source (NitroSDK spi pm.c:50-51), set by the PXI callback */
extern volatile BOOL data_021328D0; /* PMi_SyncFlag */
extern volatile BOOL data_021328D4; /* PMi_SleepEndFlag */

s32 sub_0200e024(void);
void sub_0200d8f4(u32 x);
s32 func_0200d5c4(s32 a, s32 b, s32 c, s32 d);

s32 func_arm9_0200DD20(u32 a, u32 b)
{
    if (sub_0200e024() == 0) {
        return 1;
    }
    data_021328D0 = 0;
    sub_0200d8f4(0x03006000);
    while (data_021328D0 == 0) {
    }
    data_021328D0 = 0;
    data_021328D4 = 0;
    func_0200d5c4(0, 2, 0, 0);
    sub_0200d8f4(0x02006100 | (a & 0xff));
    sub_0200d8f4((b & 0xffff) | 0x01010000);
    return 0;
}

