#include "types.h"

/* Thumb. Stores c in 0x0225246C, copies or clears a 0x50-byte block at 0x02252484, runs two helpers and
   sets the state word at 0x02252478 (8 on success). */
extern u32 data_0225246C;
extern u32 data_02252478;
extern u32 data_02252480;
extern u32 data_02252484;
extern s32 func_02006B84(void);
extern void func_02006B98(s32 v);
extern void func_020075BC(void *dst, void *src, u32 size);
extern void func_02007528(void *dst, s32 val, u32 size);
extern void func_0200748C(void *dst, void *src, u32 size);
extern s32 func_0222AE8C(void);
extern s32 func_0208403C(u32 a, u32 b, u32 c);

s32 func_ov03_0222AB90(void *a, void *b, u32 c) {
    s32 r4 = func_02006B84();
    data_0225246C = c;
    if (b != NULL) {
        func_020075BC(b, (void *)data_02252484, 0x50);
    } else {
        func_02007528((void *)data_02252484, 0, 0x50);
    }
    func_0200748C(a, (void *)data_02252480, 0xC0);
    if (func_0222AE8C() == 1) {
        data_02252478 = 8;
        func_02006B98(r4);
        return 1;
    }
    if (data_02252478 == 3) {
        if (func_0208403C(data_02252480, data_02252484, data_0225246C) == 3) {
            data_02252478 = 8;
            func_02006B98(r4);
            return 1;
        }
    }
    func_02006B98(r4);
    return 0;
}
