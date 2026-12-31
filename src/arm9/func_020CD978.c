#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 h;
    u8 pad[0x2c];
    s32 sl[10];
    u8 pad2[0x1c];
    s32 f74;
} S020CD978;

extern S020CD978 *sub_020cda0c(s32);
extern void sub_0202e678(s32, s32);

s32 func_arm9_020CD978(s32 p)
{
    s32 i;
    S020CD978 *o;
    if (p == 0) {
        return 0;
    }
    o = sub_020cda0c(p);
    if (o == 0) {
        return 0;
    }
    i = 0;
    do {
        if (p == o->sl[i]) {
            break;
        }
        i++;
    } while (i < 8);
    if (p == o->f74) {
        sub_0202e678(o->h, 0x40);
        o->f74 = 0;
    }
    if (i < 7) {
        do {
            o->sl[i] = o->sl[i + 1];
            i++;
        } while (i < 7);
    }
    o->sl[i] = 0;
    return 1;
}
