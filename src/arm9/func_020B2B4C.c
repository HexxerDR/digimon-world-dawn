#include "types.h"

/* GameSpy GP: gpiProcessConnectionManager (older version: no keep-alive, 0x800 input growth) */
typedef struct {
    char *buffer;
    s32 size;
    s32 len;
} GPIBuffer;

typedef struct {
    u8 pad0[0x1d4];
    s32 cmSocket; /* 0x1d4 */
    s32 connectState; /* 0x1d8 */
    GPIBuffer socketBuffer; /* 0x1dc */
    u8 pad1e8[4];
    char *inputBuffer; /* 0x1ec */
    s32 inputBufferSize; /* 0x1f0 */
    GPIBuffer outputBuffer; /* 0x1f4 */
} GPIConnection;

typedef struct GPIOperation GPIOperation;

extern char data_0212B640[];
extern char data_0212B644[];
extern char data_0212B670[];
extern char data_0212B678[];
extern char data_0212B684[];
extern char data_0212B694[];
extern char data_0212B69C[];
extern char data_0212B6C4[];
extern char data_0212B6CC[];
extern char data_0212B6D4[];
extern char data_0212B704[];

void sub_020b77b4(GPIConnection **, GPIBuffer *);
s32 sub_020b4268(GPIConnection **, s32, GPIBuffer *, s32 *, s32, char *);
s32 sub_020b43e8(GPIConnection **, s32, GPIBuffer *, s32 *, s32 *, char *);
void sub_020bc8bc(GPIConnection **, s32, char *);
void sub_020b4ebc(GPIConnection **, s32, s32);
char *sub_0201de44(const char *, const char *);
void sub_020bcd8c(GPIConnection **, char *, ...);
char *sub_0209b9f8(void *, s32);
void sub_020bc8a8(GPIConnection **, char *);
void sub_0201a0e8(void *, const void *, s32);
void sub_0201a108(void *, const void *, s32);
s32 sub_0201fb80(const char *);
s32 sub_020b85f4(GPIConnection **, GPIOperation **, s32);
s32 sub_020b850c(GPIConnection **, GPIOperation *, char *);
s32 sub_020bccb4(GPIConnection **, char *, s32);
s32 sub_0201ddd4(const char *, const char *, s32);
s32 sub_020b3604(GPIConnection **, char *);
s32 sub_020b85b4(GPIConnection **);
void sub_020b1c0c(s32);

s32 func_arm9_020B2B4C(GPIConnection **connection)
{
    GPIConnection *iconnection;
    GPIOperation *operation;
    s32 len;
    s32 connClosed;
    s32 result;
    s32 loop;
    char *next;
    char *input;
    char *str;

    connClosed = 0;
    iconnection = *connection;
    do {
        sub_020b77b4(connection, &iconnection->outputBuffer);
        result = sub_020b4268(connection, iconnection->cmSocket, &iconnection->outputBuffer, &connClosed, 1,
                              data_0212B640);
        if (result != 0) {
            return result;
        }
        result = sub_020b43e8(connection, iconnection->cmSocket, &iconnection->socketBuffer, &len, &connClosed,
                              data_0212B640);
        if (result != 0) {
            if (result != 3) {
                return result;
            }
            sub_020bc8bc(connection, 5, data_0212B644);
            sub_020b4ebc(connection, 3, 1);
            return 3;
        }
        while ((next = sub_0201de44(iconnection->socketBuffer.buffer, data_0212B670)) != NULL) {
            *next = '\0';
            sub_020bcd8c(connection, data_0212B678, iconnection->socketBuffer.buffer);
            len = next - iconnection->socketBuffer.buffer;
            if (len > iconnection->inputBufferSize) {
                int increase = len;
                void *tempPtr;

                if (len < 0x800) {
                    increase = 0x800;
                }
                iconnection->inputBufferSize += increase;
                tempPtr = sub_0209b9f8(iconnection->inputBuffer, iconnection->inputBufferSize + 1);
                if (tempPtr == NULL) {
                    sub_020bc8a8(connection, data_0212B684);
                    return 1;
                }
                iconnection->inputBuffer = tempPtr;
            }
            sub_0201a0e8(iconnection->inputBuffer, iconnection->socketBuffer.buffer, len + 1);
            iconnection->socketBuffer.len -= (next + 7) - iconnection->socketBuffer.buffer;
            sub_0201a108(iconnection->socketBuffer.buffer, next + 7, iconnection->socketBuffer.len + 1);
            input = iconnection->inputBuffer;
            str = sub_0201de44(input, data_0212B694);
            if (str != NULL) {
                int id = sub_0201fb80(str + 4);

                if (!sub_020b85f4(connection, &operation, id)) {
                    sub_020bcd8c(connection, data_0212B69C, id);
                } else {
                    result = sub_020b850c(connection, operation, iconnection->inputBuffer);
                    if (result != 0) {
                        return result;
                    }
                }
            } else {
                if (sub_020bccb4(connection, input, 1)) {
                    return 4;
                }
                input = iconnection->inputBuffer;
                if (sub_0201ddd4(input, data_0212B6C4, 4) == 0) {
                    result = sub_020b3604(connection, input);
                    if (result != 0) {
                        return result;
                    }
                } else if (sub_0201ddd4(input, data_0212B6CC, 10) != 0) {
                    sub_020bcd8c(connection, data_0212B6D4);
                }
            }
        }
        if (connClosed) {
            iconnection->connectState = 4;
            sub_020bc8bc(connection, 7, data_0212B704);
            sub_020b4ebc(connection, 3, 1);
            return 0;
        }
        loop = sub_020b85b4(connection);
        if (loop) {
            sub_020b1c0c(10);
        }
    } while (loop);
    return 0;
}
