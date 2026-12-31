#include "types.h"
#include "arm9_d.h"

typedef struct { u16 h[8]; } Blob16;

extern u32 sub_0201db5c(s32);
extern s32 sub_0209fb30(s32, u32, void *, s32);
extern s32 sub_020dd108(Blob16, Blob16);
extern void sub_020dd0f8(void *, void *);
extern u8 *g_arm9_021FA884;

void func_arm9_020DE184(s32 idx, s32 unused, s32 fd)
{
    Blob16 recv;
    Blob16 mine;

    if (sub_0209fb30(fd, sub_0201db5c(fd), &recv, 0x10) != 0x10) {
        return;
    }
    if (sub_020dd108(recv, *(Blob16 *)(*(u8 **)(g_arm9_021FA884 + 0x1228) + idx * 0x10 + 0x100)) == 0) {
        sub_020dd0f8(&recv, *(u8 **)(g_arm9_021FA884 + 0x1228) + 0x100 + idx * 0x10);
        *(u8 *)(*(u8 **)(g_arm9_021FA884 + 0x1228) + 0x200) = 1;
    }
}
