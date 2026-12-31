#include "types.h"
#include "arm9_ca.h"

// Override the header's void version to take u32
extern u32 func_arm9_02082478(u32);

extern s32 func_arm9_02049800(s32);
extern u8 *sub_02082320(char *, s32);
extern s16 sub_020306ec(s32);
extern void sub_0203e950(u8);
extern void func_arm9_0203EC50(void *);

extern s32 g_arm9_021699F0;
extern u8 g_arm9_02042F88[];

void func_arm9_02046EF8(s32 param_1) {
    u32 uVar1;
    s32 iVar2, iVar3;
    u8 *iVar4;
    
    uVar1 = func_arm9_02082478((u32)g_arm9_021699F0);
    iVar2 = func_arm9_02049800(param_1);
    iVar3 = func_arm9_02049800(param_1);
    iVar4 = sub_02082320((char *)g_arm9_02042F88, 0x107);
    
    *(s32 *)(iVar4 + 0x1c) = 0;
    *(s32 *)(iVar4 + 0x20) = 0;
    *(u16 *)(iVar4 + 0x24) = 0;
    *(u16 *)(iVar4 + 0x26) = (u16)iVar2;
    *(u16 *)(iVar4 + 0x28) = (u16)iVar3;
    *(u16 *)(iVar4 + 0x2a) = (u16)sub_020306ec(iVar3);
    *(u8 *)(iVar4 + 0x32) = *(u8 *)(uVar1 + 0x25);
    *(u16 *)(iVar4 + 0x30) = *(u16 *)(uVar1 + 0x2e);
    *(u16 *)(iVar4 + 0x64) = *(u16 *)(uVar1 + 0x26);
    *(u16 *)(iVar4 + 0x38) = *(u16 *)(param_1 + 2);
    sub_0203e950(*(u16 *)(param_1 + 2) & 0xff);
    func_arm9_0203EC50((void *)param_1);
}
