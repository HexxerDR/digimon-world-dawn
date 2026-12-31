#include "types.h"

typedef unsigned long long u64_t;

void func_02007528(void *dst, u8 val, s32 len);
s32 func_02093990(const u16 *p, s32 n);
void func_020075BC(const void *src, void *dst, u32 len);
u64_t func_02092A48(const u16 *p);
u64_t func_02092A38(const u16 *p);
u64_t func_02092A2C(const u16 *p);
u64_t func_02092A5C(const u16 *p);
s32 func_0201A108(void *a, const void *b, s32 c);
void func_020934F4(u16 *dst, const u16 *src, u16 digit, s32 n);
s32 func_0209367C(const u16 *a, const u16 *b, s32 n);
void func_0209372C(u16 *dst, const u16 *a, const u16 *b, s32 n);

// CPSi_big_div (hgss libCPS cps_bignum.c template)
/* Names and order of the locals: debug info of a newer build of this library. It lists them line by
   line, with one line between guess and ca where no variable is recorded. The copy workBuf is a guess
   for that line: declared there it matches, on any other line or without it it does not. The
   reference decompilations have no such copy. */
void func_arm9_020931B0(u16 *quotient, const u16 *numerator, const u16 *denominator, u16 *remainder, int digits, u16 *work)
{
    int digits_a;
    int digits_b;
    int i;
    u64_t msd;
    u32 guess;
    u16 *workBuf = work;
    u16 *ca;
    u16 *cca;

    ca = workBuf + digits;
    cca = ca + digits;
    func_02007528(ca, 0, digits * 4);
    digits_a = func_02093990(numerator, digits);
    digits_b = func_02093990(denominator, digits);
    if (digits_a > 0 && digits_b > 0) {
        i = digits_b + (digits - digits_a) - 1;
        if (i >= digits) {
            func_020075BC(numerator, cca, digits * 2);
            goto finish;
        }
        func_020075BC(numerator, ca + i, digits_a * 2);
        if (digits_b > 2) {
            msd = func_02092A48(denominator + digits_b - 1);
        } else if (digits_b > 1) {
            msd = func_02092A38(denominator + digits_b - 1);
        } else {
            msd = func_02092A2C(denominator + digits_b - 1);
        }
        for (; i < digits; i++) {
            func_0201A108(ca + 1, ca, (digits * 2 - 1) * 2);
            guess = (u32)(func_02092A5C(cca + digits_b) / msd);
            if (guess > 0xFFFF) {
                guess = 0xFFFF;
            }
            for (;;) {
                func_020934F4(workBuf, denominator, (u16)guess, digits);
                if (func_0209367C(cca, workBuf, digits) >= 0) {
                    break;
                }
                guess--;
            }
            func_0209372C(cca, cca, workBuf, digits);
            ca[0] = (u16)guess;
        }
    }
finish:
    if (quotient) {
        func_020075BC(ca, quotient, digits * 2);
    }
    if (remainder) {
        func_020075BC(cca, remainder, digits * 2);
    }
}
