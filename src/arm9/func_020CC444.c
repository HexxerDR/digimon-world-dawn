#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x64];
    u16 h64;
    u8 pad66[0x28];
    u16 h8e;
} O020CC444;

extern void func_022A85D0(void *);
extern void func_022A8898(void);
extern void func_022A8848(void);
extern u8 g_arm9_021F7C24[];

void func_arm9_020CC444(void)
{
    O020CC444 *o = (O020CC444 *)sub_0208245c();

    switch (o->h64) {
    case 0:
        func_022A85D0(o);
        o->h64++;
        break;
    case 1:
        func_022A8898();
        if (o->h8e != 0) {
            o->h64++;
        }
        break;
    case 2:
        func_022A8848();
        g_arm9_021F7C24[0] = 0x40;
        o->h64++;
        break;
    case 3:
        break;
    }
}


