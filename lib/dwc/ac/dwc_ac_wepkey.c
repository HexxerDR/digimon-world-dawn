/* dwc_ac_wepkey of the DWC library (NitroDWC): recognises Nintendo's own access points by their SSID and makes their WEP keys from it.
 * Public code: hgss, lib/NitroDWC/src/ap_connect.c, except 02096840 (pokebw2, lib/dwc/src/ac/dwc_ac_wepkey.c) and 0209662C (our own C).
 * Changed by hand: types and names after pokebw2, whose dwc_ac_wepkey.c also gives the file its name and its borders. */
#include <string.h>
#include <nitro.h>
#include <nitro/math.h>
#include <ac/dwc_ac_wepkey.h>

/* The order of these six definitions was found by a script (for this file only): 9 of the 720 orders
 * give the ROM's order of the data, and this one is close to pokebw2's (SHMASKkey0, SHMASKkey1, the two tables, MASKkey0, MASKkey1).
 * Not proven to be the original one. ROM: MASKkey0's text 02129470, MASKkey1's 02129480, SHMASKkey1's 02129490, SHMASKkey0's 021294AC;
 * ACWW and pokediamond have the same order. */
static char * SHMASKkey0 ="952uybjnpmu903bia@bk5m[-";

static const u8 CONV_BYTE_TABLE[13] = { 5, 1, 12, 4, 2, 3, 10, 0, 11, 7, 9, 8, 6 };
static const u8 CONV_4BIT_TABLE[16] = { 10, 13, 14, 8, 9, 3, 6, 0, 12, 5, 2, 7, 11, 1, 15, 4 };

static char * SHMASKkey1 = "38g6zxjk20gvmv]6^=j&%vY1";
static char * MASKkey1 = "%(egEr)ag(s&m";
static char * MASKkey0 = "gwi'6&fs=0Nf~";

static void decodeSSID(const u8 * ssid, u8 * out);
static void makeShopWepKey(const u8 * in, u8 * key);
static void makeUsbWepKey(const u8 * in, u8 * key);
static int codetovalue(u8 c);
static int db64(const u8 * src, u8 * dest, u32 length, u32 capacity);

BOOL DWCi_AC_CheckNintendoShopAP (const u8 * ssid)
{
    u8 buf[0x18];

    decodeSSID(ssid, buf);
    return memcmp(buf, "NDWCSHAP", 8) == 0;
}

void DWCi_AC_GetNintendoShopWepKey (const u8 * ssid, u8 * key)
{
    u8 buf[0x18];

    decodeSSID(ssid, buf);
    makeShopWepKey(buf, key);
}

void DWCi_AC_GetPostalCode (const u8 * ssid, u8 * spotInfo)
{
    u8 buf[0x18];

    decodeSSID(ssid, buf);
    if (memcmp(buf, "NDWCSHAP", 8)) {
        return;
    }
    MI_CpuCopy8(buf + 8, spotInfo, 10);
}

BOOL DWCi_AC_CheckNintendoUsbAP (const u8 * ssid)
{
    return memcmp(ssid, "NWCUSBAP", 8) == 0;
}

void DWCi_AC_GetNintendoUSBWepKey (const u8 * ssid, u8 * key)
{
    makeUsbWepKey(ssid + 12, key);
}

static void decodeSSID (const u8 * ssid, u8 * out)
{
    u8 order[0x18] = { 0x17, 0x14, 0x11, 0x0d, 0x0b, 0x06, 0x0f, 0x0e, 0x09, 0x15, 0x0c, 0x04,
                       0x02, 0x01, 0x12, 0x10, 0x05, 0x03, 0x13, 0x0a, 0x07, 0x08, 0x00, 0x16 };
    int i;

    db64(ssid, out, 0x20, 0x18);
    for (i = 0; i < 0x18; i++) {
        out[i] = out[i] ^ SHMASKkey0[i];
    }
    for (i = 0; i < 0x18; i++) {
        u8 slot = i;
        u8 from = i;
        u8 next;
        u8 old;
        u8 value = out[i];

        while (order[from] != 0xff) {
            next = order[from];
            old = out[next];
            out[order[slot]] = value;
            order[from] = 0xff;
            slot = next;
            from = next;
            value = old;
        }
    }
    for (i = 0; i < 0x18; i++) {
        out[i] = out[i] ^ SHMASKkey1[i];
    }
}

static void makeShopWepKey (const u8 * in, u8 * key)
{
    MATHMD5Context context;
    u8 digest[20];

    MATH_MD5Init(&context);
    MATH_MD5Update(&context, in, 0x18);
    MATH_MD5GetHash(&context, digest);
    MI_CpuCopy8(digest + 3, key, 13);
}

static void makeUsbWepKey (const u8 * in, u8 * key)
{
    int i;
    u8 copy[13];
    int value;

    for (i = 0; i < 13; i++) {
        key[i] = in[i] ^ in[13 + i % 7];
    }
    for (i = 0; i < 7; i++) {
        key[3 + i] ^= in[13 + i];
    }
    for (i = 0; i < 13; i++) {
        key[i] ^= MASKkey0[i];
    }
    MI_CpuCopy8(key, copy, 13);
    for (i = 0; i < 13; i++) {
        key[CONV_BYTE_TABLE[i]] = copy[i];
    }
    for (i = 0; i < 13; i++) {
        key[i] ^= MASKkey1[i];
    }
    for (i = 0; i < 13; i++) {
        value = key[i];
        key[i] = (CONV_4BIT_TABLE[(value >> 4) & 0xf] << 4) | CONV_4BIT_TABLE[value & 0xf];
    }
    for (i = 0; i < 3; i++) {
        key[i] ^= key[i + 6];
        key[i + 3] ^= key[i + 9];
        key[i + 6] ^= key[i + 3];
        key[i + 9] ^= key[i];
        key[12] = key[12] ^ key[i];
    }
}

static int codetovalue (u8 c)
{
    if (c >= 'A' && c <= 'Z') {
        return c - 'A';
    }
    if (c >= 'a' && c <= 'z') {
        return c - 'a' + 26u;
    }
    if (c >= '0' && c <= '9') {
        return c - '0' + 52u;
    }
    if (c == '+') {
        return 62;
    }
    if (c == '/') {
        return 63;
    }
    return -(c != '=');
}

static int db64 (const u8 * src, u8 * dest, u32 length, u32 capacity)
{
    u32 group;
    u32 last;
    int k;
    u32 bits;
    int i;
    int rest;
    int whole;
    int size = (length * 3) >> 2;
    int j;

    if (capacity >= (length * 3) >> 2) {
        rest = length & 3;
        whole = length - rest;
    } else {
        return -1;
    }
    for (i = 0; i < whole; i += 4) {
        bits = 0;
        for (j = 0; j < 4; j++) {
            bits |= codetovalue(src[i + j]) << ((3 - j) * 6);
        }
        group = bits;
        for (k = 0; k < 3; k++) {
            dest[(i / 4) * 3 + k] = ((u8 *)&group)[2 - k];
        }
    }
    if (rest) {
        last = 0;
        bits = 0;
        for (j = 0; j < rest; j++) {
            bits |= codetovalue(src[whole + j]) << ((3 - j) * 6);
            last |= bits;
        }
        for (k = 0; k < rest; k++) {
            dest[(whole * 3) / 4 + k] = ((u8 *)&last)[2 - k];
        }
    }
    return size;
}
