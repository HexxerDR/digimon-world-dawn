#include "types.h"
#include "ov00_t.h"

extern u8 D_022172D4[];
extern void func_020604E8(void);
extern void func_ov00_021FEE60(void);
extern void func_ov00_02200C64(void);
extern void func_0204CBA0(u16, u16, void *);

void func_ov00_02203660(void)
{
    func_020604E8();
    func_ov00_021FEE60();
    func_ov00_02200C64();
    func_0204CBA0(0x4000, 1, D_022172D4);
}
