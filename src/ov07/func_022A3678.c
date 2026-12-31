#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad[0xb2];
    s16 a;
    s16 b;
} G4980;

typedef struct {
    s32 v[10];
} Blk;

extern G4980 g_022A4980;
extern Blk g_022A4A20;
void func_02051BC4(void *);

void func_ov07_022A3678(void)
{
    if (g_022A4980.a != 0 && g_022A4980.b != 0) {
        func_02051BC4(&g_022A4A20);
        __clear(&g_022A4A20, sizeof(g_022A4A20));
    }
}
