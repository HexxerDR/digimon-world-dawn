#include "types.h"
#include "ov07_u.h"

typedef struct {
    s32 v[10];
} Blk;

typedef struct {
    u8 pad0[0x12];
    s16 a12;
    s16 a14;
    u8 pad1[0xda - 0x16];
    s16 ada;
    s16 adc;
} G4980;

typedef struct {
    u8 pad0[2];
    s16 a2;
    s16 a4;
    u8 pad1[0x2a - 6];
    s16 a2a;
    s16 a2c;
} G4A80;

extern G4980 g_022A4980;
extern Blk g_blk4980;
extern G4A80 g_022A4A80;
extern Blk g_022A4A98;
extern Blk g_022A4A70;
extern Blk g_022A4A48;
void func_02051BC4(void *);

void func_ov07_022A3950(void)
{
    if (g_022A4980.a12 != 0 && g_022A4980.a14 != 0) {
        func_02051BC4(&g_blk4980);
        __clear(&g_blk4980, sizeof(Blk));
    }
    if (g_022A4A80.a2a != 0 && g_022A4A80.a2c != 0) {
        func_02051BC4(&g_022A4A98);
        __clear(&g_022A4A98, sizeof(g_022A4A98));
    }
    if (g_022A4A80.a2 != 0 && g_022A4A80.a4 != 0) {
        func_02051BC4(&g_022A4A70);
        __clear(&g_022A4A70, sizeof(g_022A4A70));
    }
    if (g_022A4980.ada != 0 && g_022A4980.adc != 0) {
        func_02051BC4(&g_022A4A48);
        __clear(&g_022A4A48, sizeof(g_022A4A48));
    }
}
