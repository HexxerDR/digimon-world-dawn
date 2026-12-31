#include "types.h"

/* DWCi_Auth_AddPostFields (NitroDWC auth_request.c) */

typedef struct {
    unsigned long long userId;
} AuthState;

extern AuthState data_021F5014;
extern s32 data_021F5034[];
extern s32 g_arm9_021F5008[];
extern u8 data_02129560[];
extern u8 data_02129574[];
extern u8 data_0212956C[];
extern u8 data_0212957C[];
extern u8 data_02129584[];
extern u8 data_02129588[];
extern u8 data_02129590[];
extern u32 sub_0201DB5C(u8 *p);
extern s32 sub_020993C0(u8 *a, u8 *b, u8 *c, u32 d);
extern s32 sub_020987D0(u8 *a, void *b);
extern s32 sub_02098484(u8 *a, u8 *b, s32 c);
extern s32 sub_02021BBC(s32 a);

s32 func_arm9_020975B8(u8 *p, u8 *q, s32 n) {
    u8 buf[0x98];

    if (data_021F5014.userId == 0) {
        if (sub_020993C0(p, data_0212956C, data_02129560, sub_0201DB5C(data_02129560)) != 0) {
            return 8;
        }
    } else {
        if (sub_020993C0(p, data_0212956C, data_02129574, sub_0201DB5C(data_02129574)) != 0) {
            return 8;
        }
        if (sub_020993C0(p, data_0212957C, q, sub_0201DB5C(q)) != 0) {
            return 8;
        }
    }
    if (sub_020987D0(buf, &data_021F5014) == 0) {
        return 5;
    }
    if (sub_02098484(p, buf, data_021F5034[0]) == 0) {
        return 8;
    }
    if (g_arm9_021F5008[0] == 1) {
        if (sub_020993C0(p, data_02129588, data_02129584, sub_0201DB5C(data_02129584)) != 0) {
            return 8;
        }
    }
    if (sub_02021BBC(n) != 0) {
        if (sub_020993C0(p, data_02129590, (u8 *)n, sub_02021BBC(n) * 2) != 0) {
            return 8;
        }
    }
    return 0;
}
