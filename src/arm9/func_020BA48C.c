#include "types.h"

/* GameSpy GP: gpiProcessSearch (gpiSearch.c, same line numbers as ntrtwl NitroDWC's gpiSearch.c) */

typedef struct {
    char *buffer;
    s32 size;
    s32 len;
    s32 pos;
} GPIBuffer;

typedef struct {
    s32 type;
    s32 sock;
    GPIBuffer inputBuffer;
    GPIBuffer outputBuffer;
    char nick[31];
    char uniquenick[21];
    char email[51];
    char firstname[31];
    char lastname[31];
    char password[31];
    char cdkey[65];
    s32 icquin;
    s32 skip;
    s32 productID;
    s32 processing;
    s32 remove;
} GPISearchData;

typedef void (*GPCallback)(void *connection, void *arg, void *param);

typedef struct {
    GPCallback callback;
    void *param;
} GPICallback;

typedef struct GPIOperation {
    s32 type;
    void *data;
    s32 blocking;
    GPICallback callback;
    s32 state;
    s32 id;
    s32 result;
    struct GPIOperation *pnext;
} GPIOperation;

typedef struct {
    u8 pad0[0x198];
    s32 sessKey; /* 0x198 */
    u8 pad19c[4];
    s32 profileid; /* 0x1a0 */
    u8 pad1a4[0x418 - 0x1a4];
    s32 errorCode; /* 0x418 */
    u8 pad41c[0x46c - 0x41c];
    s32 productID; /* 0x46c */
    s32 namespaceID; /* 0x470 */
} GPIConnection;

typedef GPIConnection *GPConnection;

typedef struct {
    s32 profile;
    char nick[31];
    char uniquenick[21];
    char firstname[31];
    char lastname[31];
    char email[51];
} GPProfileSearchMatch;

typedef struct {
    s32 result;
    s32 numMatches;
    s32 more;
    GPProfileSearchMatch *matches;
} GPProfileSearchResponseArg;

typedef struct {
    s32 result;
    char email[51];
    s32 isValid;
} GPIsValidEmailResponseArg;

typedef struct {
    s32 result;
    char email[51];
    s32 numNicks;
    char **nicks;
    char **uniquenicks;
} GPGetUserNicksResponseArg;

typedef struct {
    s32 profile;
    char nick[31];
    s32 status;
    char statusString[256];
} GPFindPlayerMatch;

typedef struct {
    s32 result;
    s32 productID;
    s32 numMatches;
    GPFindPlayerMatch *matches;
} GPFindPlayersResponseArg;

typedef struct {
    s32 result;
    s32 profile;
} GPCheckResponseArg;

typedef struct {
    s32 result;
    s32 profile;
} GPNewUserResponseArg;

typedef struct {
    s32 result;
    s32 numProfiles;
    GPProfileSearchMatch *profiles;
} GPGetReverseBuddiesResponseArg;

typedef struct {
    s32 result;
    s32 numSuggestedNicks;
    char **suggestedNicks;
} GPSuggestUniqueNickResponseArg;

extern char data_0212C60C[]; /* "Out of memory." */
extern char data_0212C63C[]; /* "gpiSearch.c" */
extern char data_0212C648[]; /* "SM" */
extern char data_0212C64C[];
extern char data_0212C678[];
extern char data_0212C684[];
extern char data_0212C690[];
extern char data_0212C69C[];
extern char data_0212C6AC[];
extern char data_0212C6B4[];
extern char data_0212C6C4[];
extern char data_0212C6CC[];
extern char data_0212C6D8[];
extern char data_0212C6E4[];
extern char data_0212C6F0[];
extern char data_0212C6F8[];
extern char data_0212C700[];
extern char data_0212C708[];
extern char data_0212C710[];
extern char data_0212C71C[];
extern char data_0212C728[];
extern char data_0212C730[];
extern char data_0212C73C[];
extern char data_0212C748[];
extern char data_0212C750[];
extern char data_0212C75C[];
extern char data_0212C76C[];
extern char data_0212C77C[]; /* "0" */
extern char data_0212C780[];
extern char data_021F5BD0[]; /* __GSIACGamename */
extern char data_0212C78C[]; /* "\\final\\" */
extern char data_0212C794[];
extern char data_0212C7C0[]; /* "bsrdone" */
extern char data_0212C7C8[]; /* "more" */
extern char data_0212C7D0[]; /* "bsr" */
extern char data_0212C7D4[]; /* "nick" */
extern char data_0212C7DC[]; /* "uniquenick" */
extern char data_0212C7E8[]; /* "firstname" */
extern char data_0212C7F4[]; /* "lastname" */
extern char data_0212C800[]; /* "email" */
extern char data_0212C808[]; /* "Error reading from the search server." */
extern char data_0212C830[]; /* "vr" */
extern char data_0212C834[]; /* "nr" */
extern char data_0212C838[]; /* "ndone" */
extern char data_0212C840[]; /* "psrdone" */
extern char data_0212C848[]; /* "psr" */
extern char data_0212C84C[]; /* "status" */
extern char data_0212C854[]; /* "statuscode" */
extern char data_0212C860[]; /* "cur" */
extern char data_0212C864[]; /* "\\pid\\" */
extern char data_0212C86C[]; /* "nur" */
extern char data_0212C870[]; /* "others" */
extern char data_0212C878[]; /* "odone" */
extern char data_0212C880[]; /* "o" */
extern char data_0212C884[]; /* "first" */
extern char data_0212C88C[]; /* "last" */
extern char data_0212C894[]; /* "us" */
extern char data_0212C898[]; /* "usdone" */
extern char data_0212C8A0[]; /* "count == arg->numSuggestedNicks" */

void sub_02019ad4(void *, void *, s32, s32);
s32 sub_020b4268(GPConnection *, s32, GPIBuffer *, s32 *, s32, const char *);
s32 sub_020bcab8(GPConnection *, s32, s32 *);
void sub_020bc8bc(GPConnection *, s32, const char *);
s32 sub_020b4ebc(GPConnection *, s32, s32);
s32 sub_020b4958(GPConnection *, GPIBuffer *, const char *);
s32 sub_020b4920(GPConnection *, GPIBuffer *, s32);
s32 sub_020b43e8(GPConnection *, s32, GPIBuffer *, s32 *, s32 *, const char *);
char *sub_0201de44(const char *, const char *);
s32 sub_020bccb4(GPConnection *, const char *, s32);
s32 sub_020bc8e8(GPConnection *, const char *, s32 *, char *, char *);
s32 sub_0201dcc0(const char *, const char *);
void *sub_0209b9f8(void *, u32);
s32 sub_020bc8a8(GPConnection *, const char *);
void *sub_0201a154(void *, s32, u32);
s32 sub_0201fb80(const char *);
void sub_020bcd98(char *, const char *, s32);
s32 sub_020bc12c(GPConnection *, const char *, const char *, const char *, const char *, const char *, s32, s32,
                 s32, GPCallback, void *);
void sub_0209b9e0(void *);
void *sub_0209ba14(u32);
s32 sub_020b4e10(GPConnection *, GPICallback, void *, GPIOperation *, s32);
char *sub_0201db78(char *, const char *);
s32 sub_020bcbac(const char *, const char *, char *, s32);
void sub_020b1c0c(s32);

#define assertWithLine(e, line) \
    if (!(e)) {                 \
        sub_02019ad4(#e, data_0212C63C, 0, line); \
    }

#define Error(connection, result, string) \
    {                                     \
        sub_020bc8a8(connection, string); \
        return (result);                  \
    }

#define CallbackError(connection, result, code, string) \
    {                                                   \
        sub_020bc8bc(connection, code, string);         \
        sub_020b4ebc(connection, result, 0);            \
        return result;                                  \
    }

#define CallbackFatalError(connection, result, code, string) \
    {                                                        \
        sub_020bc8bc(connection, code, string);              \
        sub_020b4ebc(connection, result, 1);                 \
        return result;                                       \
    }

#define CHECK_RESULT(result)                \
    {                                       \
        s32 __result__ = (result);          \
        if (__result__ != 0) {              \
            return __result__;              \
        }                                   \
    }

#define freeclear(mem)      \
    {                       \
        sub_0209b9e0(mem);  \
        (mem) = NULL;       \
    }

s32 func_arm9_020BA48C(GPConnection *connection, GPIOperation *operation)
{
    int state;
    GPISearchData *data;
    char key[512];
    char value[512];
    s32 done;
    int index;
    int oldIndex;
    s32 loop;
    s32 more;
    GPICallback callback;
    GPIConnection *iconnection = (GPIConnection *)*connection;
    int len;
    s32 connClosed;
    s32 result;
    void *tempPtr;
    s32 doneParsingMatch;
    int rcode;
    int pid;
    GPProfileSearchMatch *match;

    data = (GPISearchData *)operation->data;

    if (operation->blocking)
        loop = 1;
    else
        loop = 0;

    do {
        CHECK_RESULT(sub_020b4268(connection, data->sock, &data->outputBuffer, &connClosed, 1, data_0212C648));

        if (operation->state == 1) {
            CHECK_RESULT(sub_020bcab8(connection, data->sock, &state));

            if (state == 4)
                CallbackError(connection, 4, 0xd01, data_0212C64C);

            if (state == 3) {
                if (data->type == 1) {
                    sub_020b4958(connection, &data->outputBuffer, data_0212C678);
                    sub_020b4958(connection, &data->outputBuffer, data_0212C684);
                    sub_020b4920(connection, &data->outputBuffer, iconnection->sessKey);
                    sub_020b4958(connection, &data->outputBuffer, data_0212C690);
                    sub_020b4920(connection, &data->outputBuffer, iconnection->profileid);
                    sub_020b4958(connection, &data->outputBuffer, data_0212C69C);
                    sub_020b4920(connection, &data->outputBuffer, iconnection->namespaceID);
                    if (data->nick[0] != '\0') {
                        sub_020b4958(connection, &data->outputBuffer, data_0212C6AC);
                        sub_020b4958(connection, &data->outputBuffer, data->nick);
                    }
                    if (data->uniquenick[0] != '\0') {
                        sub_020b4958(connection, &data->outputBuffer, data_0212C6B4);
                        sub_020b4958(connection, &data->outputBuffer, data->uniquenick);
                    }
                    if (data->email[0] != '\0') {
                        sub_020b4958(connection, &data->outputBuffer, data_0212C6C4);
                        sub_020b4958(connection, &data->outputBuffer, data->email);
                    }
                    if (data->firstname[0] != '\0') {
                        sub_020b4958(connection, &data->outputBuffer, data_0212C6CC);
                        sub_020b4958(connection, &data->outputBuffer, data->firstname);
                    }
                    if (data->lastname[0] != '\0') {
                        sub_020b4958(connection, &data->outputBuffer, data_0212C6D8);
                        sub_020b4958(connection, &data->outputBuffer, data->lastname);
                    }
                    if (data->icquin != 0) {
                        sub_020b4958(connection, &data->outputBuffer, data_0212C6E4);
                        sub_020b4920(connection, &data->outputBuffer, data->icquin);
                    }
                    if (data->skip > 0) {
                        sub_020b4958(connection, &data->outputBuffer, data_0212C6F0);
                        sub_020b4920(connection, &data->outputBuffer, data->skip);
                    }
                } else if (data->type == 2) {
                    sub_020b4958(connection, &data->outputBuffer, data_0212C6F8);
                    sub_020b4958(connection, &data->outputBuffer, data_0212C6C4);
                    sub_020b4958(connection, &data->outputBuffer, data->email);
                } else if (data->type == 3) {
                    sub_020b4958(connection, &data->outputBuffer, data_0212C700);
                    sub_020b4958(connection, &data->outputBuffer, data_0212C6C4);
                    sub_020b4958(connection, &data->outputBuffer, data->email);

                    sub_020b4958(connection, &data->outputBuffer, data_0212C708);
                    sub_020b4958(connection, &data->outputBuffer, data->password);

                    sub_020b4958(connection, &data->outputBuffer, data_0212C69C);
                    sub_020b4920(connection, &data->outputBuffer, iconnection->namespaceID);
                } else if (data->type == 4) {
                    sub_020b4958(connection, &data->outputBuffer, data_0212C710);
                    sub_020b4958(connection, &data->outputBuffer, data_0212C684);
                    sub_020b4920(connection, &data->outputBuffer, iconnection->sessKey);
                    sub_020b4958(connection, &data->outputBuffer, data_0212C690);
                    sub_020b4920(connection, &data->outputBuffer, iconnection->profileid);
                    sub_020b4958(connection, &data->outputBuffer, data_0212C71C);
                    sub_020b4920(connection, &data->outputBuffer, data->productID);
                } else if (data->type == 5) {
                    sub_020b4958(connection, &data->outputBuffer, data_0212C728);
                    sub_020b4958(connection, &data->outputBuffer, data_0212C6AC);
                    sub_020b4958(connection, &data->outputBuffer, data->nick);
                    sub_020b4958(connection, &data->outputBuffer, data_0212C6C4);
                    sub_020b4958(connection, &data->outputBuffer, data->email);
                    sub_020b4958(connection, &data->outputBuffer, data_0212C708);
                    sub_020b4958(connection, &data->outputBuffer, data->password);
                } else if (data->type == 6) {
                    sub_020b4958(connection, &data->outputBuffer, data_0212C730);
                    sub_020b4958(connection, &data->outputBuffer, data_0212C6AC);
                    sub_020b4958(connection, &data->outputBuffer, data->nick);
                    sub_020b4958(connection, &data->outputBuffer, data_0212C6C4);
                    sub_020b4958(connection, &data->outputBuffer, data->email);
                    sub_020b4958(connection, &data->outputBuffer, data_0212C708);
                    sub_020b4958(connection, &data->outputBuffer, data->password);
                    sub_020b4958(connection, &data->outputBuffer, data_0212C73C);
                    sub_020b4920(connection, &data->outputBuffer, iconnection->productID);
                    sub_020b4958(connection, &data->outputBuffer, data_0212C69C);
                    sub_020b4920(connection, &data->outputBuffer, iconnection->namespaceID);
                    sub_020b4958(connection, &data->outputBuffer, data_0212C6B4);
                    sub_020b4958(connection, &data->outputBuffer, data->uniquenick);
                    if (data->cdkey[0]) {
                        sub_020b4958(connection, &data->outputBuffer, data_0212C748);
                        sub_020b4958(connection, &data->outputBuffer, data->cdkey);
                    }
                } else if (data->type == 7) {
                    sub_020b4958(connection, &data->outputBuffer, data_0212C750);
                    sub_020b4958(connection, &data->outputBuffer, data_0212C684);
                    sub_020b4920(connection, &data->outputBuffer, iconnection->sessKey);
                    sub_020b4958(connection, &data->outputBuffer, data_0212C690);
                    sub_020b4920(connection, &data->outputBuffer, iconnection->profileid);
                    sub_020b4958(connection, &data->outputBuffer, data_0212C69C);
                    sub_020b4920(connection, &data->outputBuffer, iconnection->namespaceID);
                } else if (data->type == 8) {
                    sub_020b4958(connection, &data->outputBuffer, data_0212C75C);
                    sub_020b4958(connection, &data->outputBuffer, data_0212C76C);
                    sub_020b4958(connection, &data->outputBuffer, data->uniquenick);
                    sub_020b4958(connection, &data->outputBuffer, data_0212C69C);
                    sub_020b4920(connection, &data->outputBuffer, iconnection->namespaceID);
                } else {
                    if (!(0)) {
                        sub_02019ad4(data_0212C77C, data_0212C63C, 0, 629);
                    }
                }

                sub_020b4958(connection, &data->outputBuffer, data_0212C780);
                sub_020b4958(connection, &data->outputBuffer, data_021F5BD0);
                sub_020b4958(connection, &data->outputBuffer, data_0212C78C);

                operation->state = 4;
            }
        } else if (operation->state == 4) {
            result = sub_020b43e8(connection, data->sock, &data->inputBuffer, &len, &connClosed, data_0212C648);
            if (result != 0) {
                if (result == 3)
                    CallbackError(connection, 3, 0xd01, data_0212C794);
                return result;
            }

            if (sub_0201de44(data->inputBuffer.buffer, data_0212C78C) != NULL) {
                index = 0;

                operation->state = 5;

                if (sub_020bccb4(connection, data->inputBuffer.buffer, 1)) {
                    data->remove = 1;
                    return 4;
                }

                if (data->type == 1) {
                    GPProfileSearchResponseArg arg;

                    arg.result = 0;
                    arg.numMatches = 0;
                    arg.matches = NULL;
                    arg.more = 0x601;

                    done = 0;
                    do {
                        CHECK_RESULT(sub_020bc8e8(connection, data->inputBuffer.buffer, &index, key, value));

                        if (sub_0201dcc0(key, data_0212C7C0) == 0) {
                            CHECK_RESULT(sub_020bc8e8(connection, data->inputBuffer.buffer, &index, key, value));
                            if (sub_0201dcc0(key, data_0212C7C8) == 0) {
                                if (sub_0201dcc0(value, data_0212C77C) != 0)
                                    arg.more = 0x600;
                            }

                            done = 1;
                        } else if (sub_0201dcc0(key, data_0212C7D0) == 0) {
                            arg.numMatches++;
                            arg.matches = (GPProfileSearchMatch *)sub_0209b9f8(arg.matches, sizeof(GPProfileSearchMatch) * arg.numMatches);
                            if (arg.matches == NULL)
                                Error(connection, 1, data_0212C60C);
                            match = &arg.matches[arg.numMatches - 1];
                            sub_0201a154(match, 0, sizeof(GPProfileSearchMatch));

                            match->profile = sub_0201fb80(value);

                            doneParsingMatch = 0;
                            do {
                                oldIndex = index;
                                CHECK_RESULT(sub_020bc8e8(connection, data->inputBuffer.buffer, &index, key, value));

                                if (sub_0201dcc0(key, data_0212C7D4) == 0)
                                    sub_020bcd98(match->nick, value, 31);
                                else if (sub_0201dcc0(key, data_0212C7DC) == 0)
                                    sub_020bcd98(match->uniquenick, value, 21);
                                else if (sub_0201dcc0(key, data_0212C7E8) == 0)
                                    sub_020bcd98(match->firstname, value, 31);
                                else if (sub_0201dcc0(key, data_0212C7F4) == 0)
                                    sub_020bcd98(match->lastname, value, 31);
                                else if (sub_0201dcc0(key, data_0212C800) == 0)
                                    sub_020bcd98(match->email, value, 51);
                                else if ((sub_0201dcc0(key, data_0212C7D0) == 0) || (sub_0201dcc0(key, data_0212C7C0) == 0)) {
                                    doneParsingMatch = 1;
                                    index = oldIndex;
                                }
                            } while (!doneParsingMatch);
                        } else {
                            CallbackFatalError(connection, 3, 1, data_0212C808);
                        }
                    } while (!done);

                    more = arg.more;

                    callback = operation->callback;

                    if (callback.callback != NULL)
                        callback.callback(connection, &arg, callback.param);

                    if ((more == 0x600) && (arg.more == 0x600))
                        CHECK_RESULT(sub_020bc12c(connection, data->nick, data->uniquenick, data->email, data->firstname, data->lastname, data->icquin, arg.numMatches + data->skip, operation->blocking, operation->callback.callback, operation->callback.param));

                    freeclear(arg.matches);
                } else if (data->type == 2) {
                    callback = operation->callback;
                    if (callback.callback != NULL) {
                        GPIsValidEmailResponseArg *arg;

                        CHECK_RESULT(sub_020bc8e8(connection, data->inputBuffer.buffer, &index, key, value));
                        if (sub_0201dcc0(key, data_0212C830) != 0)
                            CallbackFatalError(connection, 3, 1, data_0212C808);

                        arg = (GPIsValidEmailResponseArg *)sub_0209ba14(sizeof(GPIsValidEmailResponseArg));
                        if (arg == NULL)
                            Error(connection, 1, data_0212C60C);
                        arg->result = 0;
                        sub_020bcd98(arg->email, data->email, 51);
                        if (value[0] == '0')
                            arg->isValid = 0;
                        else
                            arg->isValid = 1;

                        CHECK_RESULT(sub_020b4e10(connection, callback, arg, operation, 0));
                    }
                } else if (data->type == 3) {
                    callback = operation->callback;
                    if (callback.callback != NULL) {
                        GPGetUserNicksResponseArg *arg;

                        arg = (GPGetUserNicksResponseArg *)sub_0209ba14(sizeof(GPGetUserNicksResponseArg));
                        if (arg == NULL)
                            Error(connection, 1, data_0212C60C);
                        arg->result = 0;
                        sub_0201db78(arg->email, data->email);
                        arg->numNicks = 0;
                        arg->nicks = NULL;
                        arg->uniquenicks = NULL;

                        CHECK_RESULT(sub_020bc8e8(connection, data->inputBuffer.buffer, &index, key, value));
                        if (sub_0201dcc0(key, data_0212C834) != 0)
                            CallbackFatalError(connection, 3, 1, data_0212C808);

                        done = 0;
                        do {
                            CHECK_RESULT(sub_020bc8e8(connection, data->inputBuffer.buffer, &index, key, value));
                            if (sub_0201dcc0(key, data_0212C7D4) == 0) {
                                tempPtr = sub_0209b9f8(arg->nicks, sizeof(char *) * (arg->numNicks + 1));
                                if (tempPtr == NULL)
                                    Error(connection, 1, data_0212C60C);
                                arg->nicks = (char **)tempPtr;
                                tempPtr = sub_0209ba14(31);
                                if (tempPtr == NULL)
                                    Error(connection, 1, data_0212C60C);
                                arg->nicks[arg->numNicks] = (char *)tempPtr;
                                sub_020bcd98(arg->nicks[arg->numNicks], value, 31);
                                arg->numNicks++;
                            } else if (sub_0201dcc0(key, data_0212C7DC) == 0) {
                                if (arg->numNicks <= 0)
                                    continue;

                                tempPtr = sub_0209b9f8(arg->uniquenicks, sizeof(char *) * arg->numNicks);
                                if (tempPtr == NULL)
                                    Error(connection, 1, data_0212C60C);
                                arg->uniquenicks = (char **)tempPtr;
                                tempPtr = sub_0209ba14(21);
                                if (tempPtr == NULL)
                                    Error(connection, 1, data_0212C60C);
                                arg->uniquenicks[arg->numNicks - 1] = (char *)tempPtr;
                                sub_020bcd98(arg->uniquenicks[arg->numNicks - 1], value, 21);
                            } else if (sub_0201dcc0(key, data_0212C838) == 0) {
                                done = 1;
                            } else {
                                CallbackFatalError(connection, 3, 1, data_0212C808);
                            }
                        } while (!done);

                        CHECK_RESULT(sub_020b4e10(connection, callback, arg, operation, 3));
                    }
                } else if (data->type == 4) {
                    callback = operation->callback;
                    if (callback.callback != NULL) {
                        GPFindPlayersResponseArg *arg;
                        GPFindPlayerMatch *match;

                        arg = (GPFindPlayersResponseArg *)sub_0209ba14(sizeof(GPFindPlayersResponseArg));
                        if (arg == NULL)
                            Error(connection, 1, data_0212C60C);
                        arg->productID = data->productID;
                        arg->result = 0;
                        arg->numMatches = 0;
                        arg->matches = NULL;

                        done = 0;
                        do {
                            CHECK_RESULT(sub_020bc8e8(connection, data->inputBuffer.buffer, &index, key, value));

                            if (sub_0201dcc0(key, data_0212C840) == 0) {
                                done = 1;
                            } else if (sub_0201dcc0(key, data_0212C848) == 0) {
                                arg->numMatches++;
                                arg->matches = (GPFindPlayerMatch *)sub_0209b9f8(arg->matches, sizeof(GPFindPlayerMatch) * arg->numMatches);
                                if (arg->matches == NULL)
                                    Error(connection, 1, data_0212C60C);
                                match = &arg->matches[arg->numMatches - 1];
                                sub_0201a154(match, 0, sizeof(GPFindPlayerMatch));
                                match->status = 1;

                                match->profile = sub_0201fb80(value);

                                doneParsingMatch = 0;
                                do {
                                    oldIndex = index;
                                    CHECK_RESULT(sub_020bc8e8(connection, data->inputBuffer.buffer, &index, key, value));

                                    if (sub_0201dcc0(key, data_0212C84C) == 0)
                                        sub_020bcd98(match->statusString, value, 256);
                                    else if (sub_0201dcc0(key, data_0212C7D4) == 0)
                                        sub_020bcd98(match->nick, value, 31);
                                    if (sub_0201dcc0(key, data_0212C854) == 0)
                                        match->status = sub_0201fb80(value);
                                    else if ((sub_0201dcc0(key, data_0212C848) == 0) || (sub_0201dcc0(key, data_0212C840) == 0)) {
                                        doneParsingMatch = 1;
                                        index = oldIndex;
                                    }
                                } while (!doneParsingMatch);
                            } else {
                                CallbackFatalError(connection, 3, 1, data_0212C808);
                            }
                        } while (!done);

                        CHECK_RESULT(sub_020b4e10(connection, callback, arg, operation, 4));
                    }
                } else if (data->type == 5) {
                    callback = operation->callback;
                    if (callback.callback != NULL) {
                        GPCheckResponseArg *arg;

                        CHECK_RESULT(sub_020bc8e8(connection, data->inputBuffer.buffer, &index, key, value));
                        if (sub_0201dcc0(key, data_0212C860) != 0)
                            CallbackFatalError(connection, 3, 1, data_0212C808);

                        rcode = sub_0201fb80(value);
                        if (rcode) {
                            iconnection->errorCode = rcode;
                            pid = 0;
                        } else {
                            if (!sub_020bcbac(data->inputBuffer.buffer, data_0212C864, value, sizeof(value)))
                                CallbackFatalError(connection, 3, 1, data_0212C808);
                            pid = sub_0201fb80(value);
                        }

                        arg = (GPCheckResponseArg *)sub_0209ba14(sizeof(GPCheckResponseArg));
                        if (arg == NULL)
                            Error(connection, 1, data_0212C60C);
                        arg->result = rcode;
                        arg->profile = pid;

                        CHECK_RESULT(sub_020b4e10(connection, callback, arg, operation, 0));
                    }
                } else if (data->type == 6) {
                    callback = operation->callback;
                    if (callback.callback != NULL) {
                        GPNewUserResponseArg *arg;

                        CHECK_RESULT(sub_020bc8e8(connection, data->inputBuffer.buffer, &index, key, value));
                        if (sub_0201dcc0(key, data_0212C86C) != 0)
                            CallbackFatalError(connection, 3, 1, data_0212C808);

                        rcode = sub_0201fb80(value);
                        if (rcode)
                            iconnection->errorCode = rcode;
                        if (!sub_020bcbac(data->inputBuffer.buffer, data_0212C864, value, sizeof(value))) {
                            if (rcode == 0)
                                CallbackFatalError(connection, 3, 1, data_0212C808);
                            pid = 0;
                        } else
                            pid = sub_0201fb80(value);

                        arg = (GPNewUserResponseArg *)sub_0209ba14(sizeof(GPNewUserResponseArg));
                        if (arg == NULL)
                            Error(connection, 1, data_0212C60C);
                        arg->result = rcode;
                        arg->profile = pid;

                        CHECK_RESULT(sub_020b4e10(connection, callback, arg, operation, 0));
                    }
                } else if (data->type == 7) {
                    callback = operation->callback;
                    if (callback.callback != NULL) {
                        GPGetReverseBuddiesResponseArg *arg;

                        arg = (GPGetReverseBuddiesResponseArg *)sub_0209ba14(sizeof(GPGetReverseBuddiesResponseArg));
                        if (arg == NULL)
                            Error(connection, 1, data_0212C60C);
                        arg->result = 0;
                        arg->numProfiles = 0;
                        arg->profiles = NULL;

                        CHECK_RESULT(sub_020bc8e8(connection, data->inputBuffer.buffer, &index, key, value));
                        if (sub_0201dcc0(key, data_0212C870) != 0)
                            CallbackFatalError(connection, 3, 1, data_0212C808);

                        done = 0;
                        do {
                            CHECK_RESULT(sub_020bc8e8(connection, data->inputBuffer.buffer, &index, key, value));

                            if (sub_0201dcc0(key, data_0212C878) == 0) {
                                done = 1;
                            } else if (sub_0201dcc0(key, data_0212C880) == 0) {
                                tempPtr = sub_0209b9f8(arg->profiles, sizeof(GPProfileSearchMatch) * (arg->numProfiles + 1));
                                if (tempPtr == NULL)
                                    Error(connection, 1, data_0212C60C);
                                arg->profiles = (GPProfileSearchMatch *)tempPtr;
                                match = &arg->profiles[arg->numProfiles];
                                sub_0201a154(match, 0, sizeof(GPProfileSearchMatch));
                                arg->numProfiles++;

                                match->profile = sub_0201fb80(value);

                                doneParsingMatch = 0;
                                do {
                                    oldIndex = index;
                                    CHECK_RESULT(sub_020bc8e8(connection, data->inputBuffer.buffer, &index, key, value));

                                    if (sub_0201dcc0(key, data_0212C7D4) == 0)
                                        sub_020bcd98(match->nick, value, 31);
                                    else if (sub_0201dcc0(key, data_0212C7DC) == 0)
                                        sub_020bcd98(match->uniquenick, value, 21);
                                    else if (sub_0201dcc0(key, data_0212C884) == 0)
                                        sub_020bcd98(match->firstname, value, 31);
                                    else if (sub_0201dcc0(key, data_0212C88C) == 0)
                                        sub_020bcd98(match->lastname, value, 31);
                                    else if (sub_0201dcc0(key, data_0212C800) == 0)
                                        sub_020bcd98(match->email, value, 51);
                                    else if ((sub_0201dcc0(key, data_0212C880) == 0) || (sub_0201dcc0(key, data_0212C878) == 0)) {
                                        doneParsingMatch = 1;
                                        index = oldIndex;
                                    }
                                } while (!doneParsingMatch);
                            } else {
                                CallbackFatalError(connection, 3, 1, data_0212C808);
                            }
                        } while (!done);

                        CHECK_RESULT(sub_020b4e10(connection, callback, arg, operation, 8));
                    }
                } else if (data->type == 8) {
                    callback = operation->callback;
                    if (callback.callback != NULL) {
                        int count = 0;
                        GPSuggestUniqueNickResponseArg *arg;

                        arg = (GPSuggestUniqueNickResponseArg *)sub_0209ba14(sizeof(GPSuggestUniqueNickResponseArg));
                        if (arg == NULL)
                            Error(connection, 1, data_0212C60C);
                        arg->result = 0;
                        arg->numSuggestedNicks = 0;
                        arg->suggestedNicks = NULL;

                        CHECK_RESULT(sub_020bc8e8(connection, data->inputBuffer.buffer, &index, key, value));
                        if (sub_0201dcc0(key, data_0212C894) != 0)
                            CallbackFatalError(connection, 3, 1, data_0212C808);
                        arg->numSuggestedNicks = sub_0201fb80(value);

                        arg->suggestedNicks = (char **)sub_0209ba14(sizeof(char *) * arg->numSuggestedNicks);
                        if (!arg->suggestedNicks)
                            Error(connection, 1, data_0212C60C);

                        done = 0;
                        do {
                            CHECK_RESULT(sub_020bc8e8(connection, data->inputBuffer.buffer, &index, key, value));
                            if (sub_0201dcc0(key, data_0212C7D4) == 0) {
                                arg->suggestedNicks[count] = sub_0209ba14(21);
                                if (arg->suggestedNicks[count] == NULL)
                                    Error(connection, 1, data_0212C60C);
                                sub_020bcd98(arg->suggestedNicks[count], value, 21);
                                count++;
                            } else if (sub_0201dcc0(key, data_0212C898) == 0) {
                                if (!(count == arg->numSuggestedNicks)) {
                                    sub_02019ad4(data_0212C8A0, data_0212C63C, 0, 1301);
                                }
                                arg->numSuggestedNicks = count;

                                done = 1;
                            } else {
                                CallbackFatalError(connection, 3, 1, data_0212C808);
                            }
                        } while (!done);

                        CHECK_RESULT(sub_020b4e10(connection, callback, arg, operation, 9));
                    }
                } else {
                    if (!(0)) {
                        sub_02019ad4(data_0212C77C, data_0212C63C, 0, 1322);
                    }
                }

                data->remove = 1;

                loop = 0;
            }
        }
        if (loop)
            sub_020b1c0c(10);
    } while (loop);

    return 0;
}
