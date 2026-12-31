#include "types.h"

/* Thumb. Init routine: refuses while the state word 0x022524E8 is 1..5, stores its arguments in globals, runs the
   0x0222E698 step and the callback at 0x022524B4, then clears a 232-byte table at 0x022526A8 and sets the flags. */
extern s32 data_022524E8;
extern u32 data_0225035C;
extern u32 data_0225252C;
extern u32 data_022524B4;
extern u32 data_022524BC;
extern u32 data_02250354;
extern s32 data_02252524;
extern s32 data_02252528;
extern u32 data_022524E0;
extern u8 data_022525E8[];
extern u32 data_02250358;
extern u32 data_022524C0;
typedef struct { u32 w[58]; } Blk232;
extern Blk232 data_022526A8;
extern s32 data_02252514;
extern s32 func_0222E698(u32 a);
extern void func_0222B2BC(void);
extern u32 func_0222B5D4(void);
extern s32 func_02004A58(void);
extern s32 func_02005104(void *o, u32 a, u32 b, u32 c, u32 d, u32 e);
extern void func_02004DB8(void *o);
extern void func_ov03_0222D15C(void);

s32 func_ov03_0222B3E8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    s32 res;
    if (data_022524E8 >= 1 && data_022524E8 <= 5) {
        return -10;
    }
    data_0225035C = a1;
    data_022524E8 = 7;
    data_0225252C = a2;
    data_022524B4 = a3;
    data_022524BC = a4;
    data_02250354 = a5;
    res = func_0222E698(a1);
    data_02252524 = 1;
    if (res < 0) {
        data_02252528 = res;
        return res;
    }
    data_022524E0 = ((u32 (*)(u32))data_022524B4)(data_02250354);
    if (data_022524E0 == 0) {
        data_02252528 = -1;
        return -1;
    }
    if (func_02004A58() != 1) {
        data_02252528 = -9;
        return -9;
    }
    func_02005104(data_022525E8, (u32)func_ov03_0222D15C, 0, data_022524E0 + (data_02250354 & ~7u), data_02250354, a0);
    data_022524E8 = 1;
    {
        u32 t = func_0222B5D4();
        data_02250358 = t + 0xEA60;
    }
    data_022524C0 = 0;
    __clear(&data_022526A8, sizeof(data_022526A8));
    func_0222B2BC();
    func_02004DB8(data_022525E8);
    data_02252514 = 1;
    return 1;
}


