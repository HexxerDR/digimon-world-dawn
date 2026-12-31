#include "types.h"
#include "ov00_t.h"

typedef struct { s32 f0; s32 src; s32 dst; s32 f0c; s32 f10; s16 f14; s16 f16; } Req;
typedef struct { s32 w[0x1c]; } Tbl;
extern Tbl D_022172D4;
extern u8 D_0218A504[];
extern u8 D_0218AA0C[2][0x1000];
extern s32 sub_020023ec(void);
extern s32 sub_0200233c(void);
extern s32 sub_02002640(void);
extern s32 sub_02002534(void);
extern void sub_02049f5c(void *);
extern void sub_0204cbb4(u16, s32, void *);
extern void sub_0207ec20(s32, void *, s32, s32, u16, u16);
extern void sub_0207ee30(s32);

void func_ov00_022017B4(void)
{
    Req r = {0, 0, 0, 0, 0, 0, 0};
    if (D_022172D4.w[4] != 0) {
        r.src = D_022172D4.w[4] + 4;
        r.dst = sub_020023ec();
        r.f14 = *(s32 *)D_022172D4.w[4];
        sub_02049f5c(&r);
    }
    if (D_022172D4.w[0xa] != 0) {
        r.src = D_022172D4.w[0xa] + 4;
        r.dst = sub_0200233c();
        r.f14 = *(s32 *)D_022172D4.w[0xa];
        sub_02049f5c(&r);
    }
    if (D_022172D4.w[6] != 0) {
        sub_0204cbb4(0, *(u32 *)D_022172D4.w[6] >> 1, (void *)(D_022172D4.w[6] + 4));
    }
    if (D_022172D4.w[9] != 0) {
        sub_0204cbb4(0, *(u32 *)D_022172D4.w[9] >> 1, (void *)(D_022172D4.w[9] + 4));
    }
    if (D_022172D4.w[8] != 0) {
        sub_0207ec20(D_022172D4.w[8] + 4, D_0218AA0C[0], 0, 0, *(u16 *)(D_0218A504 + 0x30), *(u16 *)(D_0218A504 + 0x36));
        r.src = (s32)D_0218AA0C[0];
        r.dst = sub_02002640();
        r.f14 = 0x1000;
        sub_02049f5c(&r);
    }
    if (D_022172D4.w[0xd] != 0) {
        sub_0207ec20(D_022172D4.w[0xd] + 4, D_0218AA0C[1], 0, 0, *(u16 *)(D_0218A504 + 0x32), *(u16 *)(D_0218A504 + 0x38));
        r.src = (s32)D_0218AA0C[1];
        r.dst = sub_02002534();
        r.f14 = 0x1000;
        sub_02049f5c(&r);
    }
    if (D_022172D4.w[0x10] != 0) {
        sub_0207ee30(D_022172D4.w[0x10]);
        D_022172D4.w[0x10] = 0;
    }
    if (D_022172D4.w[0x11] != 0) {
        sub_0207ee30(D_022172D4.w[0x11]);
        D_022172D4.w[0x11] = 0;
    }
    if (D_022172D4.w[0x13] != 0) {
        sub_0207ee30(D_022172D4.w[0x13]);
        D_022172D4.w[0x13] = 0;
    }
    if (D_022172D4.w[0x14] != 0) {
        sub_0207ee30(D_022172D4.w[0x14]);
        D_022172D4.w[0x14] = 0;
    }
}
