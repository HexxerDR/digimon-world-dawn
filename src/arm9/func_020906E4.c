#include "types.h"

s32 func_020907BC(u8 a, u8 b);
s32 func_020907CC(u8 *p, s32 n, s32 m);
void func_020075BC(u8 *src, u8 *dst, s32 n);
void func_02007528(void *p, u8 v, s32 n);

// Layout from the ROM listing: resumed 0x30, cipher suite 0x32, client random 0x34, state 0x455
struct SslConn {
    u8 pad0[0x30];
    u8 resumed;
    u8 pad1;
    u16 cipherSuite;
    u8 clientRandom[0x20];
    u8 pad2[0x401];
    u8 state;
};

// client_hello_v2 (hgss libCPS cps_ssl_hello.c)
void func_arm9_020906E4(struct SslConn *ssl, u8 *message)
{
    int suitesLength, idLength, challengeLength, offset;
    u16 suite;
    {
        int valid = func_020907BC(message[0], message[1]);
        if (valid == 0) {
            return;
        }
    }
    suitesLength = (message[2] << 8) + message[3];
    suite = func_020907CC(message + 8, suitesLength / 3, 3);
    if (suite == 0) {
        return;
    }
    ssl->cipherSuite = suite;
    challengeLength = message[4];
    idLength = (challengeLength << 8) + message[5];
    challengeLength = (message[6] << 8) + message[7];
    ssl->resumed = 0;
    offset = suitesLength + 8 + idLength;
    message += offset;
    if (challengeLength >= 32) {
        func_020075BC(message, ssl->clientRandom, 32);
    } else {
        func_02007528(ssl->clientRandom, 0, 32 - challengeLength);
        func_020075BC(message, ssl->clientRandom + 32 - challengeLength, challengeLength);
    }
    ssl->state = 1;
    return;
}

