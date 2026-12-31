#include "types.h"
#include "ov00_t.h"

typedef struct { s32 f0; s32 src; s32 dst; s32 f0c; s32 f10; s16 f14; s16 f16; } Req;
typedef struct { s32 w[0x1c]; } Tbl;
extern Tbl D_022172D4;
extern u8 D_0218A4A0[];
extern u8 D_0218CA0C[2][0x1000];
extern s32 sub_02002434(void);
extern s32 sub_0200238c(void);
extern s32 sub_020026c0(void);
extern s32 sub_020025b4(void);
extern void sub_02049f5c(void *);
extern void func_0204CBA0(u16, s32, void *);
extern void sub_0207ec20(s32, void *, s32, s32, u16, u16);
extern void sub_0207ee30(s32);

void func_ov00_02201588(void)
{
    Req r = {0, 0, 0, 0, 0, 0, 0};
    if (D_022172D4.w[5] != 0) {
        r.src = D_022172D4.w[5] + 4;
        r.dst = sub_02002434();
        r.f14 = *(s32 *)D_022172D4.w[5];
        sub_02049f5c(&r);
    }
    if (D_022172D4.w[0xc] != 0) {
        r.src = D_022172D4.w[0xc] + 4;
        r.dst = sub_0200238c();
        r.f14 = *(s32 *)D_022172D4.w[0xc];
        sub_02049f5c(&r);
    }
    if (D_022172D4.w[0xb] != 0) {
        func_0204CBA0(0, *(u32 *)D_022172D4.w[0xb] >> 1, (void *)(D_022172D4.w[0xb] + 4));
    }
    if (D_022172D4.w[0xe] != 0) {
        func_0204CBA0(0, *(u32 *)D_022172D4.w[0xe] >> 1, (void *)(D_022172D4.w[0xe] + 4));
    }
    if (D_022172D4.w[3] != 0) {
        sub_0207ec20(D_022172D4.w[3] + 4, D_0218CA0C[0], 0, 0, *(u16 *)(D_0218A4A0 + 0x30), *(u16 *)(D_0218A4A0 + 0x36));
        r.src = (s32)D_0218CA0C[0];
        r.dst = sub_020026c0();
        r.f14 = 0x1000;
        sub_02049f5c(&r);
    }
    if (D_022172D4.w[7] != 0) {
        sub_0207ec20(D_022172D4.w[7] + 4, D_0218CA0C[1], 0, 0, *(u16 *)(D_0218A4A0 + 0x32), *(u16 *)(D_0218A4A0 + 0x38));
        r.src = (s32)D_0218CA0C[1];
        r.dst = sub_020025b4();
        r.f14 = 0x1000;
        sub_02049f5c(&r);
    }
    if (D_022172D4.w[0x19] != 0) {
        sub_0207ee30(D_022172D4.w[0x19]);
        D_022172D4.w[0x19] = 0;
    }
    if (D_022172D4.w[0x1a] != 0) {
        sub_0207ee30(D_022172D4.w[0x1a]);
        D_022172D4.w[0x1a] = 0;
    }
    if (D_022172D4.w[0x16] != 0) {
        sub_0207ee30(D_022172D4.w[0x16]);
        D_022172D4.w[0x16] = 0;
    }
    if (D_022172D4.w[0x17] != 0) {
        sub_0207ee30(D_022172D4.w[0x17]);
        D_022172D4.w[0x17] = 0;
    }
}
