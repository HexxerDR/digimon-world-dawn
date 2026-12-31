#include "types.h"

/* Thumb. Validates a 0x100-entry table at p (signed halfword limits at 0x106..0x10E, count at +4), then
   calls the helpers; returns -1 on failure. Name in the ROM listing only. */
extern s32 (*data_022522EC)(s32);
extern void (*data_022522F8)(void *);
extern u8 *data_02251534;
extern u32 data_022502A4;
extern void func_02229798(void);
extern u8 *func_0222A3F8(u32 c);
extern s32 func_022293B4(s32 v);
extern s32 func_022297F0(u8 *p);
extern void func_0222A3E4(u8 *t);
extern void func_02227F64(u32 v);

typedef struct Param_0222A2DC {
    u8 pad_00[4];
    u16 len;            /* 0x04 */
    u8 str[0x100];      /* 0x06 */
    s16 a;              /* 0x106 */
    s16 b;              /* 0x108 */
    s16 c;              /* 0x10a */
    s16 d;              /* 0x10c */
    s16 e;              /* 0x10e */
    u8 pad_110[0x116 - 0x110];
    u8 error;           /* 0x116 */
} Param_0222A2DC;

static inline s32 check_0222A2DC(Param_0222A2DC *p) {
    if (p->a == 0 || p->a < -1 || p->b < -1 || p->c == 0 || p->c < -1 || p->d < -1 || p->e < -1 ||
        p->len == 0 || p->len > 0x100 || p->str[p->len - 1] != 0) {
        return -1;
    }
    return 0;
}

s32 func_ov03_0222A2DC(Param_0222A2DC *p) {
    s32 result;
    s32 r;

    result = check_0222A2DC(p);
    if (data_022522EC == 0 || data_022522F8 == 0) {
        result = -1;
    }
    if (result == -1) {
        p->error = 0xF;
        func_02229798();
        return -1;
    }
    data_02251534 = func_0222A3F8(0x5F8);
    if (data_02251534 == 0) {
        p->error = 0xF;
        func_02229798();
        return -1;
    }
    func_022293B4(-1);
    r = func_022297F0((u8 *)p);
    func_0222A3E4(data_02251534);
    func_02229798();
    if (data_022502A4 != 0xFFFFFFFF) func_02227F64(data_022502A4);
    return r;
}