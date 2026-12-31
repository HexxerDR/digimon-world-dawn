#include "types.h"

typedef struct {
    u8 unk0[0x21];
    u8 unk21;
    u8 unk22;
    u8 unk23[2];
    u8 unk25;
    u8 unk26[6];
    u8 unk2C;
    u8 unk2D[0x2B];
    u16 *unk58;
} Obj02056EF0;

void sub_02051a04(u8, s32, s16, s32, s16, u16 *, s32, s32, s32, s32, u16);

void func_arm9_02056EF0(Obj02056EF0 *obj)
{
    u16 text[13];
    s32 i;

    for (i = 0; i < 13; i++) {
        text[i] = obj->unk58[i];
    }
    if (obj->unk21 == 3) {
        for (i = 0; i < obj->unk2C; i++) {
            /* The same test twice is on purpose, don't simplify it. The ROM works i * 2 out again for the store (fn+0x54,
               0x60), which the compiler only does when the store can be reached from two tests; it then merges the two
               compares into one. A different second value would leave a second compare. The same studio's Digimon World DS
               has such doubled tests, visible in its ROM (link_screen.c, training_menu.c, cmd_farm.c). Perhaps a slip in
               the original. */
            if (text[i] == 0xffff || text[i] == 0xffff) {
                text[i] = 0;
            }
        }
        text[obj->unk2C] = 0;
        text[obj->unk2C + 1] = 0x5e;
        text[obj->unk2C + 2] = 0xffff;
    }
    sub_02051a04(obj->unk25, 0x11, 1, 0xc, 2, text, 0x20, obj->unk22 + 2, 3, 2, 0x82);
}
