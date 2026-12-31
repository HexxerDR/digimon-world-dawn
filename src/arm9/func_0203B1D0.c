#include "types.h"

#define B8(p, o) (*(u8 *)((p) + (o)))
#define S16(p, o) (*(s16 *)((p) + (o)))
#define U16(p, o) (*(u16 *)((p) + (o)))
#define S32(p, o) (*(s32 *)((p) + (o)))
#define U32(p, o) (*(u32 *)((p) + (o)))

extern u8 data_0213DC58[];

void sub_0207c250(s32, s32);
void sub_0207c21c(s32, s32);
void sub_0207c2bc(s32, s32);
void sub_0207c284(s32, s32);
u8 *sub_0207c338(s32);
u8 *sub_0207c2f4(s32);
u8 *sub_0204fbdc(u8);
void sub_0204fe74(u8, s16, s16, s32, s32, s32);
void sub_0204ff40(u8);
void sub_020334f8(u8, u16);
void sub_020334cc(u8, u16);
void sub_020533b4(void *, s32, s32, u8);
void sub_02051bc4(u8 *);
void sub_0201a154(u8 *, s32, s32);
u8 *sub_0204a05c(u32);
void sub_0203d86c(u32, u32, u8 *, s32);
void sub_02051330(void *);
s32 sub_02052a0c(void *, s32, u16, s32);
void sub_020525b0(void *, s32, s32, u8);

void func_arm9_0203B1D0(void)
{
    s32 i;
    u8 *sl;
    u8 *sb;
    u8 *q;

    sb = data_0213DC58;
    for (i = 0; i < 3; i++) {
        if (B8(sb, 1) & 1) {
            if (S32(sb, 8) == 0) {
                if (U16(sb, 0x2a) & 1) {
                    sub_0207c250(S32(sb, 0xc), 0x10);
                    sub_0207c250(S32(sb, 0x1c), 0x10);
                    sub_0207c250(S32(sb, 0x14), 0x10);
                } else {
                    sub_0207c21c(S32(sb, 0xc), 0x10);
                    sub_0207c21c(S32(sb, 0x1c), 0x10);
                    sub_0207c21c(S32(sb, 0x14), 0x10);
                }
            } else {
                if (U16(sb, 0x2a) & 1) {
                    sub_0207c2bc(S32(sb, 0xc), 0x10);
                    sub_0207c2bc(S32(sb, 0x1c), 0x10);
                    sub_0207c2bc(S32(sb, 0x14), 0x10);
                } else {
                    sub_0207c284(S32(sb, 0xc), 0x10);
                    sub_0207c284(S32(sb, 0x1c), 0x10);
                    sub_0207c284(S32(sb, 0x14), 0x10);
                }
            }

            sl = sub_0204fbdc(B8(sb, 0));

            if (U16(sb, 0x2a) & 1) {
                q = sub_0207c338(S32(sb, 0xc));
            } else {
                q = sub_0207c2f4(S32(sb, 0xc));
            }
            if (q != 0) {
                U16(q, 2) = (S16(sl, 0xe) + (S16(sb, 2) + 4)) << 3;
                U16(q, 6) = (S16(sl, 0x10) + (S16(sb, 4) - 1)) << 3;
            }

            if (U16(sb, 0x2a) & 1) {
                q = sub_0207c338(S32(sb, 0x1c));
            } else {
                q = sub_0207c2f4(S32(sb, 0x1c));
            }
            if (q != 0) {
                U16(q, 2) = (S16(sl, 0xe) + (S16(sb, 2) + 0xd)) << 3;
                U16(q, 6) = (S16(sl, 0x10) + (S16(sb, 4) + 2)) << 3;
            }

            if (U16(sb, 0x2a) & 1) {
                q = sub_0207c338(S32(sb, 0x14));
            } else {
                q = sub_0207c2f4(S32(sb, 0x14));
            }
            if (q != 0) {
                U16(q, 2) = (S16(sl, 0xe) + S16(sb, 2)) << 3;
                U16(q, 6) = (S16(sl, 0x10) + S16(sb, 4)) << 3;
            }

            if (B8(sb, 1) & 2) {
                B8(sb, 1) = B8(sb, 1) & ~2;
                sub_0204fe74(B8(sb, 0), S16(sb, 2), S16(sb, 4), 0xd, 4, 0);
                if (S32(sb, 8) == 0) {
                    sub_0204ff40(B8(sb, 0));
                    return;
                }

                if (U16(sb, 0x2a) & 1) {
                    sub_020334f8(B8(S32(sb, 8), 0x1a), (u16)S32(sb, 0x1c));
                } else {
                    sub_020334cc(B8(S32(sb, 8), 0x1a), (u16)S32(sb, 0x1c));
                }
                sub_020533b4(sb + 0xd0, S16(sb, 2) + 6, S16(sb, 4) + 2, B8(sb, 0));
                sub_020533b4(sb + 0x174, S16(sb, 2) + 0xd, S16(sb, 4) + 2, B8(sb, 0));

                if (S16(sb, 0x6a) != 0 && S16(sb, 0x6c) != 0) {
                    sub_02051bc4(sb + 0x58);
                    sub_0201a154(sb + 0x58, 0, 0x28);
                }
                sl = sub_0204a05c(6);
                sub_0203d86c((u32)S16(S32(sb, 8), 0x76), 2, sl, 0);
                U16(sb, 0x5c) = S16(sb, 0x26) & 0xff;
                U16(sb, 0x62) = S16(sb, 0x28) + 1;
                U16(sb, 0x64) = 5;
                U16(sb, 0x6a) = 3;
                U16(sb, 0x6c) = 1;
                S32(sb, 0x74) = (s32)sub_0204a05c(0x60);
                S32(sb, 0x78) = (s32)sub_0204a05c(6);
                S32(sb, 0x58) = U16(sb, 0x2a);
                sub_02051330(sb + 0x58);
                sub_02052a0c(sb + 0x58, (s32)sl, 0, 0x270f);
                sub_020525b0(sb + 0x58, S16(sb, 2) + 0x10, S16(sb, 4) + 1, B8(sb, 0));

                if (S16(sb, 0x6a) != 0 && S16(sb, 0x6c) != 0) {
                    sub_02051bc4(sb + 0x58);
                    sub_0201a154(sb + 0x58, 0, 0x28);
                }
                sl = (u8 *)S32(sb, 8);
                U16(sb, 0x5c) = S16(sb, 0x26) & 0xff;
                U16(sb, 0x62) = S16(sb, 0x28) + 4;
                U16(sb, 0x64) = 1;
                U16(sb, 0x6a) = 8;
                U16(sb, 0x6c) = 2;
                S32(sb, 0x74) = (s32)sub_0204a05c(0x200);
                S32(sb, 0x78) = (s32)sub_0204a05c(0x20);
                S32(sb, 0x58) = U16(sb, 0x2a);
                sub_02051330(sb + 0x58);
                sub_02052a0c(sb + 0x58, (s32)(sl + 8), 0, 0x270f);
                sub_020525b0(sb + 0x58, S16(sb, 2) + 4, S16(sb, 4), B8(sb, 0));

                if (S16(sb, 0x92) != 0 && S16(sb, 0x94) != 0) {
                    sub_02051bc4(sb + 0x80);
                    sub_0201a154(sb + 0x80, 0, 0x28);
                }
                sl = sub_0204a05c(0xe);
                sub_0203d86c(U32(S32(sb, 8), 0x3c), 4, sl, 0);
                U16(sl, 8) = 0xb;
                sub_0203d86c(U32(S32(sb, 8), 0x40), 4, sl + 0xa, 0);
                U16(sb, 0x84) = S16(sb, 0x26) & 0xff;
                U16(sb, 0x8a) = S16(sb, 0x28) + 0x14;
                U16(sb, 0x8c) = 4;
                U16(sb, 0x92) = 7;
                U16(sb, 0x94) = 1;
                S32(sb, 0x9c) = (s32)sub_0204a05c(0xe0);
                S32(sb, 0xa0) = (s32)sub_0204a05c(0xe);
                S32(sb, 0x80) = U16(sb, 0x2a);
                sub_02051330(sb + 0x80);
                sub_02052a0c(sb + 0x80, (s32)sl, 0, 0x270f);
                sub_020525b0(sb + 0x80, S16(sb, 2) + 4, S16(sb, 4) + 3, B8(sb, 0));

                if (S16(sb, 0xba) != 0 && S16(sb, 0xbc) != 0) {
                    sub_02051bc4(sb + 0xa8);
                    sub_0201a154(sb + 0xa8, 0, 0x28);
                }
                sl = sub_0204a05c(0xe);
                sub_0203d86c((u32)S16(S32(sb, 8), 0x44), 4, sl, 0);
                U16(sl, 8) = 0xb;
                sub_0203d86c((u32)S16(S32(sb, 8), 0x46), 4, sl + 0xa, 0);
                U16(sb, 0xac) = S16(sb, 0x26) & 0xff;
                U16(sb, 0xb2) = S16(sb, 0x28) + 0x1f;
                U16(sb, 0xb4) = 4;
                U16(sb, 0xba) = 7;
                U16(sb, 0xbc) = 1;
                S32(sb, 0xc4) = (s32)sub_0204a05c(0xe0);
                S32(sb, 0xc8) = (s32)sub_0204a05c(0xe);
                S32(sb, 0xa8) = U16(sb, 0x2a);
                sub_02051330(sb + 0xa8);
                sub_02052a0c(sb + 0xa8, (s32)sl, 0, 0x270f);
                sub_020525b0(sb + 0xa8, S16(sb, 2) + 0xb, S16(sb, 4) + 3, B8(sb, 0));
            }
        }
        sb += 0x218;
    }
}
