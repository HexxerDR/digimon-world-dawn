#include "types.h"
#include "ov00_t.h"

typedef struct { u16 id; u8 pad[6]; } Row8b;
extern Row8b D_020FEDDA[];
extern u8 D_021721F0[];
extern s8 D_0217DC10[];
extern u8 D_0220EE60[];
extern u8 D_0220EE64[];
extern void sub_02004934(void *, void *, s32);
extern void sub_0207df58(void *, void *, void *);
extern void sub_0207dd30(void *, void *);

void func_ov00_021FFAC0(s32 i)
{
    u8 a[6];
    u8 b[26];
    u32 k = D_020FEDDA[i].id;
    if (((s32 *)D_021721F0)[k] == 0 && D_0217DC10[k] == 0) {
        sub_02004934(a, D_0220EE60, k);
        sub_0207df58(b, D_0220EE64, a);
        sub_0207dd30(&((s32 *)D_021721F0)[k], b);
    }
    D_0217DC10[k] = D_0217DC10[k] + 1;
}
