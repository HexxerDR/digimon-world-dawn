#include "types.h"
#include "ov07_u.h"

extern s32 g_0218EA0C;
extern s32 g_022A4780;
u8 *func_0208245C(void);
void func_022292BC(void);
void func_020807CC(void);
void func_020C6D28(s32, s32);

void func_ov07_02284308(void)
{
    u8 *p = func_0208245C();
    s32 v;

    func_022292BC();
    v = *(s32 *)(p + 0x94);
    if (v != 0) {
        func_020807CC();
    }
    func_020C6D28(g_0218EA0C, v);
    v = *(s32 *)(p + 0x2c);
    if (v != 0) {
        func_020807CC();
    }
    func_020C6D28(g_0218EA0C, v);
    v = *(s32 *)(p + 0x30);
    if (v != 0) {
        func_020807CC();
    }
    func_020C6D28(g_0218EA0C, v);
    v = *(s32 *)(p + 0x34);
    if (v != 0) {
        func_020807CC();
    }
    func_020C6D28(g_0218EA0C, v);
    v = *(s32 *)(p + 0x38);
    if (v != 0) {
        func_020807CC();
    }
    func_020C6D28(g_0218EA0C, v);
    g_022A4780 = 0;
}
