#include "types.h"
#include "arm9_cb.h"

extern u16 g_arm9_02134BE4;
extern u16 g_arm9_02134BEA;
extern u16 g_arm9_02134BE8;
extern u16 g_arm9_02134BE6;
extern u16 g_arm9_02134BE2;
typedef struct {
    u8 pad0[0x80];
    s32 w80;
    u8 pad84[0xe4 - 0x84];
    s32 we4;
} S0218A480;

extern S0218A480 g_arm9_0218A480;
extern u8 g_arm9_0218A47C[2]; /* bit array, set and tested bit by bit in 0x0207D83C, 0x0207D850, 0x0207D864 */

void sub_0207ee80(void);
void sub_0207e16c(void);
void sub_02075124(void);
void sub_0205ad1c(void);
void sub_0207a51c_v(void);
void sub_02067810(void);
void sub_0205ec4c(void);
void sub_0206018c(void);
void sub_02077480(void);
void sub_0205faf0(void);
void sub_0205a710(void);

void func_arm9_0207D87C(void)
{
    g_arm9_02134BE4 = 0xffff;
    g_arm9_02134BEA = 0xffff;
    g_arm9_02134BE8 = 0xffff;
    g_arm9_02134BE6 = 0xffff;
    g_arm9_02134BE2 = 0xffff;
    g_arm9_0218A480.w80 = -1;
    g_arm9_0218A480.we4 = -1;
    sub_0207ee80();
    sub_0207e16c();
    sub_02075124();
    sub_0205ad1c();
    sub_0207a51c_v();
    sub_02067810();
    sub_0205ec4c();
    __clear(g_arm9_0218A47C, sizeof(g_arm9_0218A47C));
    sub_0206018c();
    sub_02077480();
    sub_0205faf0();
    sub_0205a710();
}



