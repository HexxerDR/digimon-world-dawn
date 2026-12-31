#include "types.h"

/* GameSpy serverbrowsing/sb_serverlist.c: ProcessMainListData */

typedef struct SBServerList SBServerList;
typedef void (*SBListCallback)(SBServerList *slist, s32 reason, void *server, void *instance);

struct SBServerList {
    s32 state;                /* 0x000 */
    void *servers;            /* 0x004 */
    void *keylist;            /* 0x008 */
    u8 unkC[0x7C - 0xC];
    u8 *inbuffer;             /* 0x07C */
    s32 inbufferlen;          /* 0x080 */
    char *popularvalues[255]; /* 0x084 */
    s32 numpopularvalues;     /* 0x480 */
    s32 expectedelements;     /* 0x484 */
    SBListCallback ListCallback; /* 0x488 */
    u8 unk48C[8];
    void *instance;           /* 0x494 */
    u8 unk498[8];
    u32 mypublicip;           /* 0x4A0 */
    u32 srcip;                /* 0x4A4 */
    u16 defaultport;          /* 0x4A8 */
    u8 unk4AA[0x4BC - 0x4AA];
    u8 cryptkey[0x108];       /* 0x4BC */
    u32 queryoptions;         /* 0x5C4 */
    s32 pstate;               /* 0x5C8 */
};

typedef struct KeyInfo {
    char *keyName;
    s32 keyType;
} KeyInfo;

enum { sl_connected = 2 };
enum { slc_initiallistcomplete = 3, slc_queryerror = 5, slc_publicipdetermined = 6 };
enum { sbe_noerror = 0, sbe_allocerror = 5 };
enum { pi_cryptheader, pi_fixedheader, pi_keylist, pi_uniquevaluelist, pi_servers, pi_finished };

extern void *g_arm9_021F5B80;   /* SBNullServer */
extern char g_arm9_0212B23C[];  /* "inlen >= 0" */
extern char g_arm9_0212B22C[];  /* "sb_serverlist.c" */

extern void sub_020aef30(SBServerList *slist, u8 *key, s32 keylen);   /* InitCryptKey */
extern void sub_020abe1c(u8 *state, u8 *buf, s32 len);                /* GOADecrypt */
extern s32 sub_020af9f8(u8 *buf, s32 len);                            /* NTSLengthSB */
extern void sub_020ae8c0(SBServerList *slist, u8 *msg);               /* SBSetLastListErrorPtr */
extern void *sub_020b0aa0(s32 elemSize, s32 count, void *elemFree);   /* ArrayNew */
extern s32 sub_020b0a28(void *array);                                 /* ArrayLength */
extern char *sub_020afaa8(SBServerList *slist, u8 *str);              /* SBRefStr */
extern void sub_020b0964(void *array, void *elem);                    /* ArrayAppend */
extern s32 sub_020ae8c8(SBServerList *slist, u8 *buf, s32 len);       /* IncomingListParseServer */
extern void sub_02019ad4(char *expr, char *file, char *func, s32 line);
extern void sub_0201a108(void *dst, void *src, s32 n);                /* memmove */

s32 func_arm9_020AE470(SBServerList *slist)
{
    s32 reqlen;
    s32 keyoffset;
    s32 keylen;
    u8 *inbuf = slist->inbuffer;
    s32 inlen = slist->inbufferlen;

    switch (slist->pstate) {
    case pi_cryptheader:
        if (inlen < 1)
            break;
        reqlen = (inbuf[0] ^ 0xEC) + 2;
        if (inlen < reqlen)
            break;
        keyoffset = reqlen;
        keylen = inbuf[reqlen - 1] ^ 0xEA;
        reqlen += keylen;
        if (inlen < reqlen)
            break;
        sub_020aef30(slist, inbuf + keyoffset, keylen);
        slist->pstate = pi_fixedheader;
        inbuf += reqlen;
        inlen -= reqlen;
        sub_020abe1c(slist->cryptkey, inbuf, inlen);
        /* fall through */
    case pi_fixedheader:
        if (inlen < 6)
            break;
        __memcpy(&slist->mypublicip, inbuf, 4);
        slist->ListCallback(slist, slc_publicipdetermined, g_arm9_021F5B80, slist->instance);
        __memcpy(&slist->defaultport, inbuf + 4, 2);
        if (slist->defaultport == 0xFFFF) {
            if (sub_020af9f8(inbuf + 6, inlen - 6) == -1)
                break;
            sub_020ae8c0(slist, inbuf + 6);
            slist->ListCallback(slist, slc_queryerror, g_arm9_021F5B80, slist->instance);
            if (slist->inbuffer == NULL)
                break;
        }
        inbuf += 6;
        inlen -= 6;
        if ((slist->queryoptions & 2) || slist->defaultport == 0xFFFF) {
            slist->pstate = pi_finished;
            slist->state = sl_connected;
            break;
        }
        slist->pstate = pi_keylist;
        slist->expectedelements = -1;
        /* fall through */
    case pi_keylist:
        if (slist->expectedelements == -1) {
            if (inlen < 1)
                break;
            slist->expectedelements = inbuf[0];
            slist->keylist = sub_020b0aa0(sizeof(KeyInfo), slist->expectedelements, NULL);
            if (slist->keylist == NULL)
                return sbe_allocerror;
            inbuf++;
            inlen--;
        }
        while (slist->expectedelements > sub_020b0a28(slist->keylist)) {
            KeyInfo ki;
            s32 keylen;
            if (inlen < 2)
                break;
            keylen = sub_020af9f8(inbuf + 1, inlen - 1);
            if (keylen == -1)
                break;
            ki.keyType = inbuf[0];
            ki.keyName = sub_020afaa8(slist, inbuf + 1);
            sub_020b0964(slist->keylist, &ki);
            inbuf += keylen + 1;
            inlen -= keylen + 1;
        }
        if (slist->expectedelements > sub_020b0a28(slist->keylist))
            break;
        slist->pstate = pi_uniquevaluelist;
        slist->expectedelements = -1;
        /* fall through */
    case pi_uniquevaluelist:
        if (slist->expectedelements == -1) {
            if (inlen < 1)
                break;
            slist->expectedelements = inbuf[0];
            slist->numpopularvalues = 0;
            inbuf++;
            inlen--;
        }
        while (slist->expectedelements > slist->numpopularvalues) {
            s32 keylen = sub_020af9f8(inbuf, inlen);
            if (keylen == -1)
                break;
            slist->popularvalues[slist->numpopularvalues++] = sub_020afaa8(slist, inbuf);
            inbuf += keylen;
            inlen -= keylen;
        }
        if (slist->expectedelements > slist->numpopularvalues)
            break;
        slist->pstate = pi_servers;
        /* fall through */
    case pi_servers:
        if (inlen < 5)
            break;
        do {
            reqlen = sub_020ae8c8(slist, inbuf, inlen);
            if (reqlen == -2) {
                return sbe_allocerror;
            } else if (reqlen == -1) {
                inlen -= 5;
                inbuf += 5;
                slist->pstate = pi_finished;
                slist->state = sl_connected;
                slist->ListCallback(slist, slc_initiallistcomplete, g_arm9_021F5B80, slist->instance);
                break;
            }
            inbuf += reqlen;
            inlen -= reqlen;
            if (slist->inbuffer == NULL)
                reqlen = 0;
        } while (reqlen != 0);
        break;
    default:
        break;
    }
    if (inlen < 0) {
        sub_02019ad4(g_arm9_0212B23C, g_arm9_0212B22C, 0, 0x4AF);
    }
    if (slist->inbuffer == NULL)
        return sbe_noerror;
    if (inlen != 0) {
        sub_0201a108(slist->inbuffer, inbuf, inlen);
    }
    slist->inbufferlen = inlen;
    return sbe_noerror;
}
