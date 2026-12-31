#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0216FD60[];
u8 sub_0205A3F8(void);

s32 func_arm9_0205A1A8(void) {
    s32 i = sub_0205A3F8();
    return (g_arm9_0216FD60[i * 0x220] & 2) == 0;
}
