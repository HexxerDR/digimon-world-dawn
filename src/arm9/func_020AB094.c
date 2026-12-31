#include "types.h"

/* qr_build_partial_query_reply (GameSpy qr2.c; ntrtwl NitroDWC gs/qr2 template written literally) */
typedef unsigned char uchar;

typedef struct qr2_buffer_s {
    char buffer[0x800];
    int len;
} qr2_buffer_s, *qr2_buffer_t;

typedef struct qr2_keybuffer_s {
    uchar keys[254];
    int numkeys;
} qr2_keybuffer_s;

typedef struct qr2_implementation_s {
    u8 pad0[0x88];
    void (*server_key_callback)(int keyid, qr2_buffer_t outbuf, void *userdata);                /* 0x88 */
    void (*player_key_callback)(int keyid, int index, qr2_buffer_t outbuf, void *userdata);     /* 0x8c */
    void (*team_key_callback)(int keyid, int index, qr2_buffer_t outbuf, void *userdata);       /* 0x90 */
    void (*key_list_callback)(int keytype, qr2_keybuffer_s *keybuffer, void *userdata);         /* 0x94 */
    int (*playerteam_count_callback)(int keytype, void *userdata);                              /* 0x98 */
    u8 pad9c[0x10c - 0x9c];
    void *udata;                                                                                /* 0x10c */
} qr2_implementation_s, *qr2_t;

extern const char *g_arm9_0212ADA4[]; /* qr2_registered_key_list */
extern char g_arm9_0212ABE0[];        /* "unknown" */
extern char g_arm9_0212ABE8[];        /* "" */

void sub_020ab840(qr2_buffer_t buf, const char *s); /* qr2_buffer_addA */
typedef struct { char b[2]; } Bytes2;

/* The ROM copies cttemp inline (memcpy of 2 bytes, MSL/CW intrinsic in the original): add r0, sp, #8 kept as a
   pointer, ldrb, ldrb, strb, strb. A pair-copy loop with one iteration reproduces it; a plain memcpy call or a
   struct assignment folds the stack offsets. */
static inline void copy_pairs(void *dst, const void *src, u32 k)
{
    u8 *b;
    u8 *a;
    a = (u8 *)dst;
    b = (u8 *)src;
    do {
        *(Bytes2 *)a = *(Bytes2 *)b;
        b += 2;
        a += 2;
    } while (--k);
}

#define key_server 0
#define key_player 1
#define key_team 2
#define AVAILABLE_BUFFER_LEN(a) (0x800 - (a)->len)
#define htons(x) ((unsigned short)((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00)))

void func_arm9_020AB094(qr2_t qrec, qr2_buffer_t buf, int keytype, int keycount, uchar *keys)
{
    struct qr2_keybuffer_s kb;
    int playerteamcount;
    unsigned short cttemp;
    int i;
    int pindex;
    const char *k;
    int len;

    kb.numkeys = 0;
    if (keycount == 0)
        return;

    if (keytype == key_player || keytype == key_team) {
        if (AVAILABLE_BUFFER_LEN(buf) < sizeof(cttemp))
            return;
        playerteamcount = qrec->playerteam_count_callback(keytype, qrec->udata);
        cttemp = htons((unsigned short)playerteamcount);
        copy_pairs(buf->buffer + buf->len, &cttemp, sizeof(cttemp) / 2);
        buf->len += sizeof(cttemp);
    } else
        playerteamcount = 1;

    if (keycount == 0xFF) {
        qrec->key_list_callback(keytype, &kb, qrec->udata);
        for (i = 0; i < kb.numkeys; i++) {
            k = g_arm9_0212ADA4[kb.keys[i]];
            if (k == NULL)
                k = g_arm9_0212ABE0;
            sub_020ab840(buf, k);
            if (keytype == key_server) {
                len = buf->len;
                qrec->server_key_callback(kb.keys[i], buf, qrec->udata);
                if (len == buf->len)
                    sub_020ab840(buf, g_arm9_0212ABE8);
            }
        }
        if (AVAILABLE_BUFFER_LEN(buf) < 1)
            return;
        buf->buffer[buf->len++] = 0;
        keycount = kb.numkeys;
        keys = kb.keys;
        if (keytype == key_server)
            return;
    }
    for (pindex = 0; pindex < playerteamcount; pindex++) {
        for (i = 0; i < keycount; i++) {
            len = buf->len;
            if (keytype == key_server)
                qrec->server_key_callback(keys[i], buf, qrec->udata);
            else if (keytype == key_player)
                qrec->player_key_callback(keys[i], pindex, buf, qrec->udata);
            else if (keytype == key_team)
                qrec->team_key_callback(keys[i], pindex, buf, qrec->udata);
            if (len == buf->len)
                sub_020ab840(buf, g_arm9_0212ABE8);
        }
    }
}
