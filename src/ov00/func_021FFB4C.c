#include "types.h"
#include "ov00_t.h"

typedef struct { u16 id; u8 pad[6]; } Row8b;
typedef struct { s32 v; s32 p; } Ent8;
typedef struct { u16 v; u16 pad; s32 p; } Ent8b;
extern Row8b D_020FEDDC[];
extern Ent8b D_02174DC0[];
extern Ent8 D_02174DC4[];
extern s8 D_0217E684[];
extern u8 D_0220EE70[];
extern u8 D_0220EE74[];
extern void sub_02004934(void *, void *, s32);
extern void sub_0207df58(void *, void *, void *);
extern u16 sub_0207dd30(void *, void *);
extern void sub_0204cbb4(s32, u16, s32);

void func_ov00_021FFB4C(s32 i, s32 j)
{
    u8 a[6];
    u8 b[26];
    u32 k = D_020FEDDC[i].id;
    if (D_02174DC4[k].v == 0 && D_0217E684[k] == 0) {
        sub_02004934(a, D_0220EE70, k);
        sub_0207df58(b, D_0220EE74, a);
        D_02174DC0[k].v = sub_0207dd30(&D_02174DC0[k].p, b);
    }
    sub_0204cbb4(j * 0x10 + 0xa00, 0x10, D_02174DC4[k].v);
    D_0217E684[k] = D_0217E684[k] + 1;
}
