#include "types.h"

/* rijndaelKeySetupEnc (rijndael-alg-fst.c) */
extern const u32 data_0224EB8C[];   /* Te4 */
extern const u32 data_0224CF64[];   /* rcon */

#define GETU32(pt) (((u32)(pt)[0] << 24) ^ ((u32)(pt)[1] << 16) ^ ((u32)(pt)[2] << 8) ^ ((u32)(pt)[3]))

s32 func_ov03_0222CA28(u32 *rk, const u8 *cipherKey, s32 keyBits)
{
    s32 i = 0;
    u32 temp;

    rk[0] = GETU32(cipherKey);
    rk[1] = GETU32(cipherKey + 4);
    rk[2] = GETU32(cipherKey + 8);
    rk[3] = GETU32(cipherKey + 12);
    if (keyBits == 128) {
        for (;;) {
            temp = rk[3];
            rk[4] = rk[0] ^
                (data_0224EB8C[(temp >> 16) & 0xff] & 0xff000000) ^
                (data_0224EB8C[(temp >> 8) & 0xff] & 0x00ff0000) ^
                (data_0224EB8C[(temp) & 0xff] & 0x0000ff00) ^
                (data_0224EB8C[(temp >> 24)] & 0x000000ff) ^
                data_0224CF64[i];
            rk[5] = rk[1] ^ rk[4];
            rk[6] = rk[2] ^ rk[5];
            rk[7] = rk[3] ^ rk[6];
            if (++i >= 10) {
                return 10;
            }
            rk += 4;
        }
    }
    rk[4] = GETU32(cipherKey + 16);
    rk[5] = GETU32(cipherKey + 20);
    if (keyBits == 192) {
        for (;;) {
            temp = rk[5];
            rk[6] = rk[0] ^
                (data_0224EB8C[(temp >> 16) & 0xff] & 0xff000000) ^
                (data_0224EB8C[(temp >> 8) & 0xff] & 0x00ff0000) ^
                (data_0224EB8C[(temp) & 0xff] & 0x0000ff00) ^
                (data_0224EB8C[(temp >> 24)] & 0x000000ff) ^
                data_0224CF64[i];
            rk[7] = rk[1] ^ rk[6];
            rk[8] = rk[2] ^ rk[7];
            rk[9] = rk[3] ^ rk[8];
            if (++i >= 8) {
                return 12;
            }
            rk[10] = rk[4] ^ rk[9];
            rk[11] = rk[5] ^ rk[10];
            rk += 6;
        }
    }
    rk[6] = GETU32(cipherKey + 24);
    rk[7] = GETU32(cipherKey + 28);
    if (keyBits == 256) {
        for (;;) {
            temp = rk[7];
            rk[8] = rk[0] ^
                (data_0224EB8C[(temp >> 16) & 0xff] & 0xff000000) ^
                (data_0224EB8C[(temp >> 8) & 0xff] & 0x00ff0000) ^
                (data_0224EB8C[(temp) & 0xff] & 0x0000ff00) ^
                (data_0224EB8C[(temp >> 24)] & 0x000000ff) ^
                data_0224CF64[i];
            rk[9] = rk[1] ^ rk[8];
            rk[10] = rk[2] ^ rk[9];
            rk[11] = rk[3] ^ rk[10];
            if (++i >= 7) {
                return 14;
            }
            temp = rk[11];
            rk[12] = rk[4] ^
                (data_0224EB8C[(temp >> 24)] & 0xff000000) ^
                (data_0224EB8C[(temp >> 16) & 0xff] & 0x00ff0000) ^
                (data_0224EB8C[(temp >> 8) & 0xff] & 0x0000ff00) ^
                (data_0224EB8C[(temp) & 0xff] & 0x000000ff);
            rk[13] = rk[5] ^ rk[12];
            rk[14] = rk[6] ^ rk[13];
            rk[15] = rk[7] ^ rk[14];
            rk += 8;
        }
    }
    return i;
}