#include "types.h"

/* makeUsbWepKey (NitroDWC ac) */
extern u8 data_0211BAF8[];
extern u8 data_0211BB08[];
extern void func_020075BC(const void *src, void *dst, u32 len);
extern s8 *data_02129464;
extern s8 *data_02129468;

void func_arm9_0209662C(const u8 *in, u8 *key) {
    long i;
    int k;
    u8 copy[13];
    int v;

    for (k = 0; k < 13; k++) {
        key[k] = in[k] ^ in[13 + k % 7];
    }
    for (k = 0; k < 7; k++) {
        key[3 + k] ^= in[13 + k];
    }
    for (i = 0; i < 13; i++) {
        key[i] ^= data_02129464[i];
    }
    func_020075BC(key, copy, 13);
    for (i = 0; i < 13; i++) {
        key[data_0211BAF8[i]] = copy[i];
    }
    for (i = 0; i < 13; i++) {
        key[i] ^= data_02129468[i];
    }
    for (i = 0; i < 13; i++) {
        v = key[i];
        key[i] = (data_0211BB08[(v >> 4) & 0xF] << 4) | data_0211BB08[v & 0xF];
    }
    for (k = 0; k < 3; k++) {
        key[k] ^= key[k + 6];
        key[k + 3] ^= key[k + 9];
        key[k + 6] ^= key[k + 3];
        key[k + 9] ^= key[k];
        key[12] = key[12] ^ key[k];
    }
}
