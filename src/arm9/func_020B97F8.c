#include "types.h"

/* GameSpy GP: gpiProcessPeerAcceptingConnection (older TCP version: assert on the state, gpiRecvToBuffer,
   no reply sent on a bad signature) */
typedef struct {
    char *buffer;
    s32 size;
    s32 len;
} GPIBuffer;

typedef struct {
    s32 state;
    u8 pad4[4];
    s32 sock;
    s32 profile;
    u8 pad10[8];
    GPIBuffer inputBuffer;
    u8 pad24[4];
    GPIBuffer outputBuffer;
} GPIPeer;

typedef struct {
    u8 pad0[0x177];
    char password[0x1a0 - 0x177];
    s32 profileid;
} GPIConnection;

extern char data_0212C350[];
extern char data_0212C4A4[];
extern char data_0212C4BC[];
extern char data_0212C4DC[];
extern char data_0212C4E4[];
extern char data_0212C4EC[];
extern char data_0212C4F4[];
extern char data_0212C4FC[];
extern char data_0212C504[];
extern char data_0212C50C[];
extern char data_0212C514[];

void sub_02019ad4(void *, void *, s32, s32);
s32 sub_020b43e8(GPIConnection **, s32, GPIBuffer *, s32 *, s32 *, char *);
char *sub_0201de44(const char *, const char *);
s32 sub_0201ddd4(const char *, const char *, s32);
s32 sub_020bcbac(const char *, const char *, char *, s32);
s32 sub_0201fb80(const char *);
s32 sub_0201c50c(char *, const char *, ...);
s32 sub_0201db5c(const char *);
void sub_020b1150(const char *, s32, char *);
s32 sub_0201dcc0(const char *, const char *);
void sub_020b4958(GPIConnection **, GPIBuffer *, char *);

s32 func_arm9_020B97F8(GPIConnection **connection, GPIPeer *peer)
{
    GPIConnection *iconnection = *connection;
    char *footer;
    char *message;
    s32 result;
    s32 bytesRead;
    s32 connClosed;
    s32 pid;
    char intValue[16];
    char nick[31];
    char sig[33];
    char sigCheck[33];
    char buffer[259];

    if (!(peer->state == 0x68)) {
        sub_02019ad4(data_0212C4BC, data_0212C350, 0, 0xc1);
    }
    result = sub_020b43e8(connection, peer->sock, &peer->inputBuffer, &bytesRead, &connClosed, data_0212C4A4);
    if (result) {
        return result;
    }
    if (connClosed) {
        peer->state = 0x6a;
        return 0;
    }
    footer = sub_0201de44(peer->inputBuffer.buffer, data_0212C4DC);
    if (footer != NULL) {
        *footer = '\0';
        message = peer->inputBuffer.buffer;
        if (sub_0201ddd4(message, data_0212C4E4, 6) == 0) {
            if (!sub_020bcbac(message, data_0212C4EC, intValue, 16)) {
                peer->state = 0x6a;
                return 0;
            }
            pid = sub_0201fb80(intValue);
            if (!sub_020bcbac(peer->inputBuffer.buffer, data_0212C4F4, nick, 31)) {
                peer->state = 0x6a;
                return 0;
            }
            if (!sub_020bcbac(peer->inputBuffer.buffer, data_0212C4FC, sig, 33)) {
                peer->state = 0x6a;
                return 0;
            }
            sub_0201c50c(buffer, data_0212C504, iconnection->password, iconnection->profileid, pid);
            sub_020b1150(buffer, sub_0201db5c(buffer), sigCheck);
            if (sub_0201dcc0(sig, sigCheck) != 0) {
                sub_020b4958(connection, &peer->outputBuffer, data_0212C50C);
                sub_020b4958(connection, &peer->outputBuffer, data_0212C4DC);
                peer->state = 0x6a;
                return 0;
            }
            sub_020b4958(connection, &peer->outputBuffer, data_0212C514);
            sub_020b4958(connection, &peer->outputBuffer, data_0212C4DC);
            peer->state = 0x69;
            peer->profile = pid;
        } else {
            peer->state = 0x6a;
            return 0;
        }
        peer->inputBuffer.len = 0;
    }
    return 0;
}
