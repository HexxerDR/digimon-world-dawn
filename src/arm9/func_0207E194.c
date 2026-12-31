#include "types.h"
#include "arm9_aa.h"

typedef struct { u32 w[32]; } Blk7E194;

extern u8 g_arm9_0218A88C[];
extern u8 g_arm9_0218A8CC[];
extern Blk7E194 g_arm9_0218A7E8;
extern Blk7E194 g_arm9_0218A768;
extern Blk7E194 g_arm9_0218A6E8;
extern Blk7E194 g_arm9_0218A668;
extern Blk7E194 g_arm9_0218A5E8;
extern Blk7E194 g_arm9_0218A568;
extern s32 g_arm9_0218A480[];

void func_arm9_0207E194(void)
{
    sub_0201A154(g_arm9_0218A88C, 0, 0x20);
    __clear(&g_arm9_0218A7E8, 0x80);
    __clear(&g_arm9_0218A768, 0x80);
    __clear(&g_arm9_0218A6E8, 0x80);
    g_arm9_0218A480[3] = 0;
    sub_0201A154(g_arm9_0218A8CC, 0, 0x20);
    __clear(&g_arm9_0218A668, 0x80);
    __clear(&g_arm9_0218A5E8, 0x80);
    __clear(&g_arm9_0218A568, 0x80);
    g_arm9_0218A480[0] = 0;
}
