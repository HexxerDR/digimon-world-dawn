#include "types.h"

typedef struct {
    u8 pad0[0x10];
    s32 w10;
    s32 w14;
    u8 pad18[4];
    s16 h1c;
} O02062950;

extern u32 sub_02080aac(void);

s32 func_arm9_02062950(O02062950 *o)
{
    s32 s = o->h1c;

    if ((sub_02080aac() & 0xf0) != 0) {
        if ((sub_02080aac() & 0x10) != 0) {
            o->w10 = o->w10 + (s << 16);
            if ((sub_02080aac() & 0x40) != 0) {
                o->w14 = o->w14 - (s << 15);
            } else if ((sub_02080aac() & 0x80) != 0) {
                o->w14 = o->w14 + (s << 15);
            }
            return 1;
        }
        if ((sub_02080aac() & 0x20) != 0) {
            o->w10 = o->w10 - (s << 16);
            if ((sub_02080aac() & 0x40) != 0) {
                o->w14 = o->w14 - (s << 15);
            } else if ((sub_02080aac() & 0x80) != 0) {
                o->w14 = o->w14 + (s << 15);
            }
            return 1;
        }
        if ((sub_02080aac() & 0x40) != 0) {
            o->w14 = o->w14 - (s << 16);
        }
        if ((sub_02080aac() & 0x80) != 0) {
            o->w14 = o->w14 + (s << 16);
        }
        return 1;
    }
    return 0;
}
