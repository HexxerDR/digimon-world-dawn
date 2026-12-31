#include "types.h"
#include "arm9_d.h"

void func_arm9_0207DA60(u16 *src, u16 *dst, u16 *out, u16 *cnt)
{
    u16 n2;
    u16 n3;
    u16 n1;
    u16 *p1;
    u16 *p2;
    u16 *p3;
    u32 i;
    u32 j;
    u32 row;

    n2 = 0;
    p2 = 0;
    p3 = 0;
    n1 = 0;
    n3 = 0;
    p1 = src + 0x400;
    if (*cnt > 0x20) {
        p2 = p1 + 0x400;
        p3 = p2 + 0x400;
        n1 = 0x20;
        for (i = 0; (s32)i < 0x20; i++) {
            if (p2[i] == 0) {
                n2 = (u16)i;
                break;
            }
        }
        if (i == 0x20) {
            n2 = 0x20;
        }
        for (i = 0; (s32)i < 0x20; i++) {
            if (p3[i] == 0) {
                n3 = (u16)i;
                break;
            }
        }
        if (i == 0x20) {
            n3 = 0x20;
        }
    } else {
        for (i = 0; (s32)i < 0x20; i++) {
            if (p1[i] == 0) {
                n1 = (u16)i;
                break;
            }
        }
        if (i == 0x20) {
            n1 = 0x20;
        }
    }
    for (row = 0; (s32)row < 0x20; row++) {
        for (j = 0; (s32)j < 0x20; j++) {
            *dst++ = *src++;
        }
        if (p1 != 0) {
            for (j = 0; (s32)j < (s32)n1; j++) {
                *dst++ = *p1++;
            }
            p1 += 0x20 - n1;
        }
        if (p2 != 0) {
            for (j = 0; (s32)j < (s32)n2; j++) {
                *dst++ = *p2++;
            }
            p2 += 0x20 - n2;
        }
        if (p3 != 0) {
            for (j = 0; (s32)j < (s32)n3; j++) {
                *dst++ = *p3++;
            }
            p3 += 0x20 - n3;
        }
    }
    *out = n1 + n2 + n3 + 0x20;
}
