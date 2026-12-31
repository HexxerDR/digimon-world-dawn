#include "types.h"
#include "arm9_d.h"

extern u8 g_arm9_0214B208[];
extern u8 g_arm9_0214B20D[];
extern void sub_0207ac54(u16);
extern void sub_0207ad14(u16);

void func_arm9_0203E7D4(u8 id)
{
    u8 *e;
    s32 i;
    u8 par;
    s32 off;
    u8 *q;

    if (id >= 0x20) {
        return;
    }
    e = g_arm9_0214B208 + id * 0x88;
    if (*(u16 *)e == 0) {
        return;
    }
    for (i = 0; i < 0x10; i++) {
        if (e[i + 5] != 0xff) {
            func_arm9_0203E7D4(e[i + 5]);
        }
    }
    par = e[4];
    if (par != 0xff) {
        if ((*(u16 *)e & 0x20) == 0 && *(u16 *)(e + 0x20) != 0xffff) {
            sub_0207ac54(*(u16 *)(e + 0x20));
        }
        if ((*(u16 *)e & 0x40) == 0 && *(u16 *)(e + 0x22) != 0xffff) {
            sub_0207ad14(*(u16 *)(e + 0x22));
        }
        off = par * 0x88;
        i = 0;
        q = g_arm9_0214B208 + off;
        do {
            if (id == q[5]) {
                break;
            }
            q++;
            i++;
        } while (1);
        (g_arm9_0214B20D + off)[i] = 0xff;
    } else {
        if (*(u16 *)(e + 0x20) != 0xffff) {
            sub_0207ac54(*(u16 *)(e + 0x20));
        }
        if (*(u16 *)(e + 0x22) != 0xffff) {
            sub_0207ad14(*(u16 *)(e + 0x22));
        }
    }
    *(u16 *)e = 0;
}
