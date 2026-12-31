#include "types.h"
#include "arm9_cb.h"

typedef struct {
    u8 pad0[0x20];
    u8 *w20;
} O020D5DF4;

extern void sub_020d9be0(void);
extern void sub_020d9cd0(void);
extern void func_arm9_020823D8(u8 *);
extern void sub_02049a58(void);
extern void sub_0203e548(void);
extern s32 g_arm9_021F817C;

void func_arm9_020D5DF4(void)
{
    O020D5DF4 *o = (O020D5DF4 *)sub_0208245c();
    sub_020d9be0();
    sub_020d9cd0();
    if (o->w20 != 0) {
        func_arm9_020823D8(o->w20);
        o->w20 = 0;
    }
    sub_02049a58();
    func_arm9_02049AB4();
    func_arm9_0204BF00();
    func_arm9_0202EA98(0xc48);
    func_arm9_0202EA98(0xc49);
    sub_0203e548();
    g_arm9_021F817C = 0;
}
