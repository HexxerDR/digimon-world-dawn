#include "types.h"
#include "arm9_ca.h"

extern u8 g_0216C758[];
extern void sub_02056b1c(void);

u8 *func_arm9_02056A94(u16 id)
{
    s32 i;
    u8 *p;

    sub_02056b1c();
    p = g_0216C758;
    for (i = 0; i < 0x1b; i++) {
        if (*(u16 *)p == id) {
            return p + 4;
        }
        p += 0x4c;
    }
    p = g_0216C758;
    for (i = 0; i < 0x1b; i++) {
        if (*(u16 *)p == 0xffff) {
            break;
        }
        p += 0x4c;
    }
    func_arm9_0201A0E8((s32)(p + 4), (s32)sub_02032ccc_r(id), 0x48);
    *(u16 *)p = id;
    return p + 4;
}
