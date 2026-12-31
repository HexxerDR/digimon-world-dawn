#include "types.h"

/* GameSpy GP: gpiRecvToBuffer (older version: asserts, 0x800 growth, no raw-dump copy) */
typedef struct {
    char *buffer;
    s32 size;
    s32 len;
} GPIBuffer;

extern char data_0212B8BC[];
extern char data_0212B8EC[];
extern char data_0212B904[];
extern char data_0212B918[];
extern char data_0212B92C[];
extern char data_0212B940[];
extern char data_0212B950[];
extern char data_0212B97C[];
extern char data_0212B9A0[];

void sub_02019ad4(void *, void *, s32, s32);
char *sub_0209b9f8(void *, s32);
void sub_020bc8a8(void *, char *);
s32 sub_020b1634(s32, char *, s32, s32);
s32 sub_020b14e4(s32);
void sub_020bcd8c(void *, char *, ...);

s32 func_arm9_020B43E8(void *connection, s32 sock, GPIBuffer *inputBuffer, s32 *bytesRead, s32 *connClosed,
                       char id[3])
{
    char *buffer;
    s32 len;
    s32 size;
    s32 rcode;
    s32 total;
    s32 closed;
    s32 error;

    if (!(sock != -1)) {
        sub_02019ad4(data_0212B8EC, data_0212B8BC, 0, 0x150);
    }
    if (!(inputBuffer != NULL)) {
        sub_02019ad4(data_0212B904, data_0212B8BC, 0, 0x151);
    }
    if (!(bytesRead != NULL)) {
        sub_02019ad4(data_0212B918, data_0212B8BC, 0, 0x152);
    }
    if (!(connClosed != NULL)) {
        sub_02019ad4(data_0212B92C, data_0212B8BC, 0, 0x153);
    }
    buffer = inputBuffer->buffer;
    len = inputBuffer->len;
    size = inputBuffer->size;
    total = 0;
    closed = 0;
    do {
        if (len + 0x800 > size) {
            size = len + 0x800;
            buffer = sub_0209b9f8(buffer, size + 1);
            if (buffer == NULL) {
                sub_020bc8a8(connection, data_0212B940);
                return 1;
            }
        }
        rcode = sub_020b1634(sock, buffer + len, size - len, 0);
        if (rcode == -1) {
            error = sub_020b14e4(sock);
            if (error != -6 && error != -26 && error != -76) {
                sub_020bc8a8(connection, data_0212B950);
                return 3;
            }
        } else if (rcode == 0) {
            closed = 1;
            sub_020bcd8c(connection, data_0212B97C, id);
        } else {
            len += rcode;
            total += rcode;
        }
        buffer[len] = '\0';
    } while (rcode != -1 && !closed && total < 0x20000);
    if (total != 0) {
        sub_020bcd8c(connection, data_0212B9A0, id, total);
    }
    inputBuffer->buffer = buffer;
    inputBuffer->len = len;
    inputBuffer->size = size;
    *bytesRead = total;
    *connClosed = closed;
    return 0;
}
