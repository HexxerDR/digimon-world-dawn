#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad[0x3c];
    s32 w3c;
    s32 w40;
} O020EB408;

extern void func_arm9_020D28EC(s32, s32, s32, s32);
extern s32 sub_020ccc20(s32, s32, s32, s32, s32);

void func_arm9_020EB408(O020EB408 *o)
{
    func_arm9_020D28EC(1, 3, 0x80, 0);
    if (o->w3c < 0) {
        o->w3c = sub_020ccc20(1, 0, 2, 0xf, 6);
    }
    func_arm9_020D28EC(0, 3, 0x80, 0);
    if (o->w40 < 0) {
        o->w40 = sub_020ccc20(0, 0, 2, 0xf, 6);
    }
}
