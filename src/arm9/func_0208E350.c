#include "types.h"

typedef struct {
    u8 pad[0xc];
    void *ssl;
} CpsSocket;

s32 func_0208F964(void *ssl, u8 *record);
u32 func_02086CE8(u8 *p, u32 a, u8 *b, u32 c, CpsSocket *st);
void func_020075BC(u8 *src, u8 *dst, s32 n);

extern u8 *(*data_021F3464)(u32 size);
extern void (*data_021F3490)(void *p);

// CPSi_SslWrite2 (hgss libCPS cps_ssl.c)
s32 func_arm9_0208E350(u8 *data, u32 length, u8 *data2, s32 length2, CpsSocket *socket)
{
    void *ssl = socket->ssl;
    int total = 0;
    u8 *record;
    int left;
    int second;
    left = length + length2;
    do {
        int n;
        u32 first;

        if (left > 2895) {
            n = 2895;
        } else {
            n = left;
        }
        record = data_021F3464(n + 25);
        if (!record) {
            break;
        }
        if (length >= (u32)n) {
            first = n;
        } else {
            first = length;
        }
        second = n - first;
        func_020075BC(data, record + 5, first);
        data += first;
        length -= first;
        func_020075BC(data2, record + 5 + first, second);
        record[0] = 23;
        record[1] = 3;
        record[2] = 0;
        record[3] = n >> 8;
        data2 += second;
        record[4] = n;
        first = func_0208F964(ssl, record);
        if (func_02086CE8(record, first, NULL, 0, socket) < (u32)first) {
            n = 0;
        }
        data_021F3490(record);
        left -= n;
        total += n;
        if (!left || !n) {
            break;
        }
    } while (1);
    return total;
}



