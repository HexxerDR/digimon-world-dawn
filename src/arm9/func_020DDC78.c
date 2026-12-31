#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 w0;
    u16 f0 : 6;
    u16 f6 : 1;
    u16 f7 : 9;
    u8 pad6[0x1e];
    s32 w24;
    u8 pad28[0x1211];
    u8 b1239;
} O020DDC78;

extern O020DDC78 *g_arm9_021FA884;
extern s32 sub_020a8dbc(s32);

s32 func_arm9_020DDC78(void)
{
    O020DDC78 *o = g_arm9_021FA884;
    if (o->b1239 == 0xff) {
        return 1;
    }
    if (o->f6 == 1) {
        return 1;
    }
    if (sub_020a8dbc(o->b1239) == 0) {
        return 1;
    }
    return o->w24 != -1;
}
