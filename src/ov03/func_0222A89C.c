#include "types.h"

/* Thumb. Installs the alloc/free callbacks (0x022522EC/0x022522F8), allocates the 0x5890 work area, starts the
   helper at 0x0222AA98, then reads status bytes until one says done (6) or fails. Name in the ROM listing only. */
extern u8 data_0225230C[];
extern u8 data_022522FC[];
extern void *(*data_022522EC)(u32);
extern void (*data_022522F8)(void *);
extern void *data_022522F4;
extern void func_020059F4(void *a, void *b, u32 n);
extern s32 func_02006B84(void);
extern void func_02006B98(s32 v);
extern s32 func_0222AA98(void *cb, void *mem, u32 size);
extern void func_020058A0(void *h, u32 *buf, u32 n);
extern void func_0222A9A0(void);

s32 func_ov03_0222A89C(void *alloc, void *free) {
    s32 ok = 1;
    s32 e;
    void *mem;
    u32 v;

    func_020059F4(data_0225230C, data_022522FC, 4);
    if (alloc == 0 || free == 0) {
        return -1;
    }
    e = func_02006B84();
    data_022522EC = (void *(*)(u32))alloc;
    data_022522F8 = (void (*)(void *))free;
    func_02006B98(e);
    mem = data_022522EC(0x5890);
    data_022522F4 = mem;
    if (mem == 0) {
        return -1;
    }
    if (!func_0222AA98((void *)func_0222A9A0, mem, 0x5890)) {
        ok = 0;
    }
    while (ok) {
        func_020058A0(data_0225230C, &v, 1);
        switch (v) {
        case 4:
        case 5:
            break;
        case 6:
            return 0;
        case 0:
        case 1:
        case 2:
        case 3:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        default:
            ok = 0;
            break;
        }
    }
    data_022522F8(data_022522F4);
    return -1;
}