#include "types.h"
#include "arm9_ca.h"

/* The save data, 0x7B2C bytes. */
typedef struct {
    u8 pad0[0x5458];
    u16 map;            /* 0x5458 */
    u8 pad545a[0x7b2c - 0x545a];
} SaveData;

extern SaveData g_arm9_021357C8;
extern u8 g_02100F4C[];
extern u8 *func_arm9_0203E4F4(void);
extern void sub_020e0238(u16, s16);

void func_arm9_02046A14(u8 *p)
{
    u8 *o = func_arm9_0203E4F4();
    u8 v = g_02100F4C[g_arm9_021357C8.map - 0xec];
    if (*(s16 *)(o + 0x38) == v) return;
    *(s16 *)(o + 0x38) = v;
    sub_020e0238(*(u16 *)(p + 2), g_arm9_021357C8.map);
    func_arm9_0203EC50(p);
}
