#include "types.h"

extern unsigned long long sub_02006490(void);
extern s32 sub_02086ab0(void);
extern void sub_0208ab70(void);
extern u8 *sub_0208714c(s32 *);
extern s32 sub_0208a4b4(u8 *, u8 *);
extern void sub_02087040(s32);
extern s32 (*g_arm9_021F3498)(void);
extern u32 g_arm9_021F34B8[];
extern u32 g_arm9_021F347C;
extern u32 g_arm9_021F346C;
extern u8 g_arm9_021F34B0[];
extern u32 g_arm9_021F349C;
extern u32 g_arm9_021F34A0;
extern u32 g_arm9_021F3484;
extern u32 g_arm9_021F3470;

#define BE32(p) ((u32)(u16)(((p)[0] << 8) | (p)[1]) << 16 | (u16)(((p)[2] << 8) | (p)[3]))

s32 func_arm9_02085D9C(u32 xid, s32 n)
{
    s32 len;
    u32 start;
    s32 timeout;
    u32 now;
    s32 result;
    u8 *p;
    u8 *q;
    u8 *end;
    u32 yi;
    s32 tag;
    s32 three;

    timeout = (n + 1) * 15;
    start = (u32)(sub_02006490() >> 16);
    result = 0;
    three = 3;
    while (g_arm9_021F3498() != 0 && result == 0 && (s32)((u32)(sub_02006490() >> 16) - start) < timeout) {
        if (sub_02086ab0() == 0) {
            sub_0208ab70();
            continue;
        }
        p = sub_0208714c(&len);
        if ((u32)len > 0xf0 && p[0] == 2) {
            u16 b = *(u16 *)(p + 6);
            u16 a = *(u16 *)(p + 4);
            a = (u16)((a >> 8) | (a << 8));
            b = (u16)((b >> 8) | (b << 8));
            if (xid == (((u32)a << 16) | b)) {
                if (sub_0208a4b4(p + 0x1c, g_arm9_021F34B0) == 0) {
                    yi = BE32(p + 0x10);
                    end = p + len;
                    result = three;
                    if (p[0xec] == 0x63 && p[0xed] == 0x82 && p[0xee] == 0x53 && (q = p + 0xf0, p[0xef] == 0x63)) {
                        while (q < end && (tag = *q++) != 0xff) {
                            if (tag == 0) {
                                continue;
                            }
                            switch (tag) {
                            case 1:
                                g_arm9_021F346C = BE32(q + 1);
                                break;
                            case 3:
                                g_arm9_021F347C = BE32(q + 1);
                                break;
                            case 6:
                                if (q[0] < 8) {
                                    g_arm9_021F34B8[1] = 0;
                                } else {
                                    g_arm9_021F34B8[1] = BE32(q + 5);
                                }
                                g_arm9_021F34B8[0] = BE32(q + 1);
                                break;
                            case 0x33:
                                g_arm9_021F349C = BE32(q + 1);
                                break;
                            case 0x35:
                                switch (q[1]) {
                                case 2:
                                    result = 1;
                                    g_arm9_021F3484 = yi;
                                    break;
                                case 5:
                                    result = 2;
                                    g_arm9_021F34A0 = yi;
                                    break;
                                }
                                break;
                            case 0x36:
                                g_arm9_021F3470 = BE32(q + 1);
                                break;
                            }
                            q += q[0] + 1;
                        }
                    }
                }
            }
        }
        sub_02087040(len);
    }
    return result;
}











