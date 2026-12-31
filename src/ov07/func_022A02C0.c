#include "types.h"
#include "ov07_u.h"

extern u8 g_022A4880[];
extern u8 g_022A48FC[];
extern u8 g_022A4900[];
extern u8 g_022A4904[];
extern u8 g_022A4914[];
extern u8 g_022A4918[];
extern u8 g_022A491C[];
void sub_022a0b1c(void);
s32 *func_0205ADF0(s32);
s32 func_02081F10(void *, s32);
s32 func_02081E68(void *, s32);
s32 func_02081FB8(void *, s32);

void func_ov07_022A02C0(void)
{
    s32 *q;

    sub_022a0b1c();
    q = func_0205ADF0(0x59);
    *(s32 *)(g_022A4880 + 0x70) = func_02081F10(g_022A48FC, q[0]);
    *(s32 *)(g_022A4880 + 0x74) = func_02081E68(g_022A4900, q[1]);
    *(s32 *)(g_022A4880 + 0x78) = func_02081FB8(g_022A4904, q[2]);
    q = func_0205ADF0(0x60);
    *(s32 *)(g_022A4880 + 0x88) = func_02081F10(g_022A4914, q[0]);
    *(s32 *)(g_022A4880 + 0x8c) = func_02081E68(g_022A4918, q[1]);
    *(s32 *)(g_022A4880 + 0x90) = func_02081FB8(g_022A491C, q[2]);
}
