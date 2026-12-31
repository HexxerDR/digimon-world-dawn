#include "types.h"
#include "arm9_ca.h"

typedef struct {
    u8 pad[0xa];
    u8 m;
} K02054D10;

extern K02054D10 *sub_02032d88(void);

s32 func_arm9_02054D10(void)
{
    s32 r;
    switch (sub_02032d88()->m) {
    case 1:
        r = 1;
        break;
    case 2:
        r = 2;
        break;
    case 4:
        r = 8;
        break;
    case 3:
    case 5:
    case 6:
    case 7:
        r = 4;
        break;
    case 8:
        r = 4;
        break;
    case 9:
        r = 7;
        break;
    case 10:
        r = 0x10;
        break;
    case 11:
        r = 0x20;
        break;
    case 12:
        r = 0x40;
        break;
    }
    return r;
}
