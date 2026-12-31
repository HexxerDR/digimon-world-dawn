#include "types.h"
#include "ov03_hb.h"

extern void sub_02246fc8(s32);
extern s32 sub_02006b84(void);
extern void sub_02006b98(s32);
extern void sub_02016408(s32);
extern void sub_02247598(s32);
extern u8 *data_02253B68;

void func_ov03_022474AC(void)
{
    u32 nm;
    s32 t;
    s32 m;
    u16 i;
    sub_02246fc8(3);
    for (i = 1; i < 0x10; i++) {
        m = 1 << i;
        if ((*(u16 *)(data_02253B68 + 2) & m) != 0) {
            if ((*(u16 *)(data_02253B68 + 4) & m) == 0) {
                if ((*(u16 *)(data_02253B68 + 6) & m) == 0) {
                    nm = (u16)~m;
                    t = sub_02006b84();                    *(u16 *)(data_02253B68 + 2) = *(u16 *)(data_02253B68 + 2) & nm;
                    *(u16 *)(data_02253B68 + 4) = *(u16 *)(data_02253B68 + 4) & nm;
                    *(u16 *)(data_02253B68 + 6) = *(u16 *)(data_02253B68 + 6) & nm;
                    *(u16 *)(data_02253B68 + 8) = *(u16 *)(data_02253B68 + 8) & nm;
                    *(u16 *)(data_02253B68 + 0xa) = *(u16 *)(data_02253B68 + 0xa) & nm;
                    *(u16 *)(data_02253B68 + 0xc) = *(u16 *)(data_02253B68 + 0xc) & nm;
                    sub_02006b98(t);
                    sub_02016408(i);
                } else {
                    sub_02247598(i);
                }
            }
        }
    }
}
