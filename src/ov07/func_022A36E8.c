#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x12];
    s16 a;
    s16 b;
    u8 pad1[0x12];
} Slot28;

extern Slot28 g_022A4AC0[4];
void func_022A3678(void);
void func_02051BC4(void *);
void func_0201A154(void *, s32, s32);

void func_ov07_022A36E8(void)
{
    s32 i;
    Slot28 *s;
    func_022A3678();
    i = 0;
    s = g_022A4AC0;
    for (; i < 4; i++) {
        if (s->a != 0 && s->b != 0) {
            func_02051BC4(s);
            func_0201A154(s, 0, 0x28);
        }
        s++;
    }
}
