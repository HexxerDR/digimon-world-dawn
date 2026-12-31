#include "types.h"

/* GameSpy GP: gpiProcessPeerInitiatingConnection (older TCP version: switch with an assert default,
   gpiCheckConnect on the socket, gpiRecvToBuffer, gpiSendFromBuffer) */
typedef struct {
    char *buffer;
    s32 size;
    s32 len;
    s32 pos;
} GPIBuffer;

typedef struct GPIPeer {
    s32 state;
    u8 pad4[4];
    s32 sock;
    s32 profile;
    u8 pad10[4];
    s32 nackCount;
    GPIBuffer inputBuffer;
    GPIBuffer outputBuffer;
    u8 pad38[4];
    struct GPIPeer *pnext;
} GPIPeer;

typedef struct {
    u8 pad0[0x18];
    char *peerSig;
} GPIProfile;

typedef struct {
    u8 pad0[0x110];
    char nick[0x1a0 - 0x110];
    s32 profileid;
    u8 pad1a4[0x434 - 0x1a4];
    GPIPeer *peerList;
} GPIConnection;

extern char data_0212C350[];
extern char data_0212C3B4[];
extern char data_0212C454[];
extern char data_0212C4A4[];
extern char data_0212C4DC[];
extern char data_0212C4E4[];
extern char data_0212C4EC[];
extern char data_0212C4F4[];
extern char data_0212C4FC[];
extern char data_0212C50C[];
extern char data_0212C514[];
extern char data_0212C51C[];
extern char data_0212C540[];

void sub_02019ad4(void *, void *, s32, s32);
s32 sub_020b8e34(GPIConnection **, GPIPeer *);
s32 sub_020bcab8(GPIConnection **, s32, s32 *);
void sub_020bc8a8(GPIConnection **, char *);
s32 sub_020b9fa4(GPIConnection **, s32, GPIProfile **);
void sub_020b4958(GPIConnection **, GPIBuffer *, char *);
void sub_020b4920(GPIConnection **, GPIBuffer *, s32);
void sub_0209b9e0(void *);
s32 sub_020b9da8(GPIProfile *);
void sub_020b9f5c(GPIConnection **, GPIProfile *);
s32 sub_020b43e8(GPIConnection **, s32, GPIBuffer *, s32 *, s32 *, char *);
char *sub_0201de44(const char *, const char *);
s32 sub_0201ddd4(const char *, const char *, s32);
s32 sub_020b8fcc(GPIConnection **, GPIPeer *);
s32 sub_020b4268(GPIConnection **, s32, GPIBuffer *, s32 *, s32, char *);

s32 func_arm9_020B9A44(GPIConnection **connection, GPIPeer *peer)
{
    GPIConnection *iconnection = *connection;
    s32 state;
    s32 bytesRead;
    s32 connClosed;
    GPIProfile *profile;
    char *footer;
    s32 result;
    s32 freeSig;
    GPIPeer *other;
    char *message;

    switch (peer->state) {
    case 0x65:
        break;
    case 0x66:
        result = sub_020b8e34(connection, peer);
        if (result != 0) {
            return result;
        }
        break;
    case 0x67:
        result = sub_020bcab8(connection, peer->sock, &state);
        if (result != 0) {
            return result;
        }
        if (state == 4) {
            sub_020bc8a8(connection, data_0212C3B4);
            return 3;
        }
        if (state == 3) {
            freeSig = 1;
            if (!sub_020b9fa4(connection, peer->profile, &profile)) {
                sub_020bc8a8(connection, data_0212C3B4);
                return 3;
            }
            sub_020b4958(connection, &peer->outputBuffer, data_0212C4E4);
            sub_020b4958(connection, &peer->outputBuffer, data_0212C4EC);
            sub_020b4920(connection, &peer->outputBuffer, iconnection->profileid);
            sub_020b4958(connection, &peer->outputBuffer, data_0212C4F4);
            sub_020b4958(connection, &peer->outputBuffer, iconnection->nick);
            sub_020b4958(connection, &peer->outputBuffer, data_0212C4FC);
            sub_020b4958(connection, &peer->outputBuffer, profile->peerSig);
            sub_020b4958(connection, &peer->outputBuffer, data_0212C4DC);
            for (other = iconnection->peerList; other != NULL; other = other->pnext) {
                if (other->profile == peer->profile && other != peer && other->state <= 0x67) {
                    freeSig = 0;
                }
            }
            if (freeSig) {
                sub_0209b9e0(profile->peerSig);
                profile->peerSig = NULL;
                if (sub_020b9da8(profile)) {
                    sub_020b9f5c(connection, profile);
                }
            }
            peer->state = 0x68;
        }
        break;
    case 0x68:
        result = sub_020b43e8(connection, peer->sock, &peer->inputBuffer, &bytesRead, &connClosed, data_0212C4A4);
        if (result != 0) {
            return result;
        }
        footer = sub_0201de44(peer->inputBuffer.buffer, data_0212C4DC);
        if (footer != NULL) {
            *footer = '\0';
            message = peer->inputBuffer.buffer;
            if (sub_0201ddd4(message, data_0212C50C, 7) == 0) {
                if (++peer->nackCount > 1) {
                    sub_020bc8a8(connection, data_0212C51C);
                    return 3;
                }
                result = sub_020b8fcc(connection, peer);
                if (result != 0) {
                    return result;
                }
            } else if (sub_0201ddd4(message, data_0212C514, 6) != 0) {
                sub_020bc8a8(connection, data_0212C540);
                return 3;
            }
            peer->state = 0x69;
            peer->inputBuffer.len = 0;
        }
        break;
    default:
        sub_02019ad4(data_0212C454, data_0212C350, 0, 0x9f);
        break;
    }
    if (peer->outputBuffer.len > 0) {
        result = sub_020b4268(connection, peer->sock, &peer->outputBuffer, &connClosed, 1, data_0212C4A4);
        if (connClosed || result != 0) {
            peer->state = 0x6a;
        }
    }
    return 0;
}
