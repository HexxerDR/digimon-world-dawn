#include "types.h"
#include "ov00_t.h"

extern u8 D_022172DA[];
extern void func_02060524(void);
extern void func_ov00_021FEE9C(void);
extern void func_ov00_02200C94(void);
extern void func_0204CBB4(u16, u16, void *);

void func_ov00_02203688(void)
{
    func_02060524();
    func_ov00_021FEE9C();
    func_ov00_02200C94();
    func_0204CBB4(0x4000, 1, D_022172DA);
}
