#include "types.h"

/* Thumb. Waits while the state word at 0x022524E8 is 1..5, then runs the 0x022525E8 object cycle and an optional
   callback at 0x022524BC; returns -10 unless the counter at 0x02252524 is positive. */
extern u32 data_02252514;
extern s32 data_022524E8;
extern u32 data_022524C0;
extern u8 data_022525E8[];
extern void *data_022524E0;
extern u32 data_022524BC;
extern s32 data_02252524;
extern void func_02004B48(u32 ms);
extern s32 func_02004EC0(void *o);
extern void func_02004DB8(void *o);
extern void func_02004ED4(void *o);
extern void func_0222B2BC(void);
extern s32 func_0222E638(void);

s32 func_ov03_0222B330(void) {
    if (data_02252514 != 0) {
        s32 r6 = data_022524E8;
        u32 r5 = 100;
        data_022524C0 = 1;
        while (data_022524E8 >= 1 && data_022524E8 <= 5) {
            func_02004B48(r5);
        }
        func_02004B48(0x1F4);
        if (func_02004EC0(data_022525E8) == 0) {
            do {
                func_02004DB8(data_022525E8);
                func_02004ED4(data_022525E8);
            } while (func_02004EC0(data_022525E8) == 0);
        }
        if (data_022524E0 != NULL) {
            ((void (*)(void *))data_022524BC)(data_022524E0);
            data_022524E0 = 0;
        }
        data_02252514 = 0;
        if (r6 != data_022524E8) {
            func_0222B2BC();
        }
    }
    if (data_02252524 > 0) {
        s32 r0 = func_0222E638();
        data_02252524 = 0;
        return r0;
    }
    return -10;
}

