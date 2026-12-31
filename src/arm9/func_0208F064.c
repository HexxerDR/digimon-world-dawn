#include "types.h"

// Only the fields this function touches, at the ROM's offsets.
typedef struct SslCert0208F064 {
    u32 length;               // 0x00
    u8 *bytes;                // 0x04
} SslCert0208F064;

typedef struct Ssl0208F064 {
    u8 pad_00[0x30];
    u8 hasSession;            // 0x30
    u8 resumed;               // 0x31
    u16 cipherSuite;          // 0x32
    u8 pad_34[0x54 - 0x34];
    u8 serverRandom[0x20];    // 0x54
    u8 sessionId[0x20];       // 0x74
    u8 pad_94[0x455 - 0x94];
    u8 state;                 // 0x455
    u8 pad_456[0x820 - 0x456];
    SslCert0208F064 *serverCertificate;  // 0x820
} Ssl0208F064;

typedef struct Socket0208F064 {
    u8 pad_00[0xc];
    Ssl0208F064 *ssl;         // 0x0c
} Socket0208F064;

extern u8 *(*data_021F3464)(u32);
extern u32 data_021F4E6C;
extern void (*g_arm9_021F3490)(void *);

u32 func_020916CC(void);
void func_0208F350(void *dst, s32 len);
void func_020075BC(const void *src, void *dst, u32 len);
void func_0208F8B4(Ssl0208F064 *ssl, u8 *p, u32 len);
s32 func_02086CE8(u8 *p, u32 a, u32 b, u32 c, u8 *st);

// send_server_hello (hgss libCPS template, ROM-side ordering)
s32 func_arm9_0208F064(Socket0208F064 *socket)
{
    Ssl0208F064 *ssl;
    u8 *buffer;
    u8 *cursor;
    u8 *last;
    SslCert0208F064 *certificate;
    u32 time;
    s32 length;
    u32 count;

    ssl = socket->ssl;
    certificate = ssl->serverCertificate;
    length = certificate ? certificate->length : 0;
    time = func_020916CC();
    ssl->serverRandom[0] = time >> 24;
    ssl->serverRandom[1] = time >> 16;
    ssl->serverRandom[2] = time >> 8;
    ssl->serverRandom[3] = time;
    func_0208F350(ssl->serverRandom + 4, 28);
    buffer = data_021F3464(length + 157);
    if (buffer == NULL) {
        ssl->state = 9;
        return 1;
    }
    cursor = buffer + 5;
    cursor[0] = 2;
    cursor[1] = 0;
    cursor[2] = 0;
    cursor[3] = 0x46;
    cursor[4] = 3;
    cursor[5] = 0;
    func_020075BC(ssl->serverRandom, cursor + 6, 32);
    cursor[0x26] = 0x20;
    if (ssl->hasSession) {
        func_020075BC(ssl->sessionId, cursor + 0x27, 32);
        ssl->resumed = 1;
        cursor += 0x47;
    } else {
        func_0208F350(cursor + 0x27, 28);
        count = data_021F4E6C;
        cursor[0x43] = count >> 24;
        cursor[0x44] = count >> 16;
        cursor[0x45] = count >> 8;
        last = cursor + 0x46;
        cursor += 0x47;
        *last = count;
        func_020075BC(cursor - 0x20, ssl->sessionId, 32);
        data_021F4E6C = data_021F4E6C + 1;
        ssl->resumed = 0;
    }
    *cursor++ = ssl->cipherSuite >> 8;
    *cursor++ = ssl->cipherSuite;
    *cursor++ = 0;
    if (!ssl->resumed) {
        if (length) {
            *cursor++ = 11;
            *cursor++ = (length + 6) >> 16;
            *cursor++ = (length + 6) >> 8;
            *cursor++ = length + 6;
            *cursor++ = (length + 3) >> 16;
            *cursor++ = (length + 3) >> 8;
            *cursor++ = length + 3;
            *cursor++ = length >> 16;
            *cursor++ = length >> 8;
            *cursor++ = length;
            func_020075BC(certificate->bytes, cursor, length);
            cursor += length;
        }
        *cursor++ = 14;
        *cursor++ = 0;
        *cursor++ = 0;
        *cursor++ = 0;
    }
    length = cursor - buffer - 5;
    buffer[0] = 22;
    buffer[1] = 3;
    buffer[2] = 0;
    buffer[3] = length >> 8;
    buffer[4] = length;
    func_0208F8B4(ssl, buffer + 5, length);
    func_02086CE8(buffer, length + 5, 0, 0, (u8 *)socket);
    g_arm9_021F3490(buffer);
    return ssl->resumed;
}
