#include "types.h"

/* 0x18-byte record; same layout as the sister game's affine-parameter block (s16[4] + 4 words). */
typedef struct {
    s16 m[4];
    long f08;
    long f0C;
    long f10;
    long f14;
} Rec_02170E78;

extern u8 *sub_02082320(char *, long);
extern void sub_0207e33c(void);
extern void sub_0205b02c(void);
extern void sub_0205b140(void);
extern u8 g_arm9_02170E74[2];
extern u8 g_arm9_02170E70[2];
extern Rec_02170E78 g_arm9_02170E78[2];
extern Rec_02170E78 g_arm9_02170EA8[2];

void func_arm9_0205AD1C(void)
{
    s32 i;

    *(long *)(sub_02082320((char *)sub_0205b02c, 0x125) + 0x10) = 0;
    *(long *)(sub_02082320((char *)sub_0205b140, 0x125) + 0x10) = 0;
    for (i = 0; i < 2; i++) {
        g_arm9_02170E74[i] = 0;
        g_arm9_02170E70[i] = 0;
        __builtin__clear(&g_arm9_02170E78[i], sizeof(Rec_02170E78));
        __builtin__clear(&g_arm9_02170EA8[i], sizeof(Rec_02170E78));
    }
    sub_0207e33c();
}
