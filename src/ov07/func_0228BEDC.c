#include "types.h"
#include "ov07_u.h"

typedef struct {
    s32 a, b, c;
} Slot;

typedef struct {
    u8 pad[0x248];
    Slot s[5];
} Inner;

void func_02030714(s32);
s32 func_020307FC(void);
void func_0201A154(void *, s32, s32);
void func_0228BE78(void *, s32);

void func_ov07_0228BEDC(u8 *p)
{
    s32 n;
    func_02030714(*(s32 *)(p + 0x38));
    n = func_020307FC();
    func_0201A154(((Inner *)*(u8 **)(p + 0x1c))->s, -1, 0x3c);
    n = n + 1;
    if (n >= 5) {
        return;
    }
    func_0228BE78((s32 *)(*(u8 **)(p + 0x1c) + 0x248) + n * 3, *(s32 *)(p + 0x38));
}
