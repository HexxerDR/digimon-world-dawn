#include "types.h"
extern void sub_02051bc4(u8 *);
extern void sub_0201A154(u8 *, s32, s32);
typedef struct {
    u8 pad0[0x2e];
    s16 h2e;
    u8 pad30[0x14];
    u8 *w44;
} O0205FCD4;
void func_arm9_0205FCD4(O0205FCD4 *o)
{
    s32 i = 0;
    s32 off;
    if (o->h2e > 0) {
        off = 0;
        do {
            u8 *e = o->w44 + off;
            if (*(s16 *)(e + 0x12) != 0 && *(s16 *)(e + 0x14) != 0) {
                sub_02051bc4(e);
                sub_0201A154(o->w44 + off, 0, 0x28);
            }
            i++;
            off += 0x28;
        } while (i < o->h2e);
    }
}
