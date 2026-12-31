#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x64];
    u16 h64;
    u8 pad66[0x28];
    u16 h8e;
} O020CC398;

extern void func_022A6D18(void *);
extern void func_022A6EC8(void);
extern void func_022A6E78(void);
extern u8 g_arm9_021F7C24[];

void func_arm9_020CC398(void)
{
    O020CC398 *o = (O020CC398 *)sub_0208245c();

    switch (o->h64) {
    case 0:
        func_022A6D18(o);
        o->h64++;
        break;
    case 1:
        func_022A6EC8();
        if (o->h8e != 0) {
            o->h64++;
        }
        break;
    case 2:
        func_022A6E78();
        g_arm9_021F7C24[0] = 0x40;
        o->h64++;
        break;
    case 3:
        break;
    }
}

