#include "types.h"
#include "ov11_y.h"

void sub_0207ac0c(void);
void sub_0207ac30(void);
void func_021FD070(s32);
void func_021FD194(void);
void sub_022a6df0(u8 *);
void sub_022a73d4(void);
void sub_022a7460(void);
void sub_0204f99c(u8);
void sub_0202b404(s32);

void func_ov11_022A4E14(u8 *obj)
{
    sub_0207ac0c();
    sub_0207ac30();
    func_021FD070(0);
    func_021FD070(0x40);
    func_021FD194();
    sub_022a6df0(obj);
    sub_022a73d4();
    sub_022a7460();
    if (obj[0x94] != 0xff) {
        sub_0204f99c(obj[0x94]);
        obj[0x94] = 0xff;
    }
    if (obj[0x95] != 0xff) {
        sub_0204f99c(obj[0x95]);
        obj[0x95] = 0xff;
    }
    if (obj[0x96] != 0xff) {
        sub_0204f99c(obj[0x96]);
        obj[0x96] = 0xff;
    }
    if (obj[0x97] != 0xff) {
        sub_0204f99c(obj[0x97]);
        obj[0x97] = 0xff;
    }
    if (obj[0x98] != 0xff) {
        sub_0204f99c(obj[0x98]);
        obj[0x98] = 0xff;
    }
    if (*(s32 *)(obj + 0x3c) == -1) {
        return;
    }
    sub_0202b404(*(s32 *)(obj + 0x3c));
    *(s32 *)(obj + 0x3c) = -1;
}
