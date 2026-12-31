#include "types.h"

/* GameSpy GP: gpiCallCallback (older version: types 2,3,4,7,8,9 only) */
typedef struct {
    void (*callback)(void *, void *, void *);
    void *param;
    void *arg;
    s32 type;
} GPICallbackData;

typedef struct {
    u8 pad0[8];
    char *message;
} MsgArg;

typedef struct {
    u8 pad0[0x38];
    s32 numNicks;
    char **nicks;
    char **uniquenicks;
} NicksArg;

typedef struct {
    u8 pad0[0xc];
    void *matches;
} PMatchArg;

typedef struct {
    u8 pad0[0x10];
    char *message;
} TransferArg;

typedef struct {
    u8 pad0[8];
    void *profiles;
} RevArg;

typedef struct {
    u8 pad0[4];
    s32 numSuggestedNicks;
    char **suggestedNicks;
} SuggestArg;

extern char data_0212BA4C[];
extern char data_0212BA6C[];
extern char data_0212BA7C[];

void sub_02019ad4(void *, void *, s32, s32);
void sub_0209b9e0(void *);

void func_arm9_020B4C1C(void *connection, GPICallbackData *data)
{
    s32 type;

    if (!(data->callback != NULL)) {
        sub_02019ad4(data_0212BA4C, data_0212BA6C, 0, 0x6e);
    }
    if (!(data->arg != NULL)) {
        sub_02019ad4(data_0212BA7C, data_0212BA6C, 0, 0x6f);
    }
    data->callback(connection, data->arg, data->param);
    type = data->type;
    if (type == 2) {
        sub_0209b9e0(((MsgArg *)data->arg)->message);
        ((MsgArg *)data->arg)->message = NULL;
    } else if (type == 3) {
        s32 i;
        NicksArg *arg = data->arg;

        for (i = 0; i < arg->numNicks; i++) {
            sub_0209b9e0(arg->nicks[i]);
            arg->nicks[i] = NULL;
            sub_0209b9e0(arg->uniquenicks[i]);
            arg->uniquenicks[i] = NULL;
        }
        sub_0209b9e0(arg->nicks);
        arg->nicks = NULL;
        sub_0209b9e0(arg->uniquenicks);
        arg->uniquenicks = NULL;
    } else if (type == 4) {
        PMatchArg *arg = data->arg;

        sub_0209b9e0(arg->matches);
        arg->matches = NULL;
    } else if (type == 7) {
        TransferArg *arg = data->arg;

        if (arg->message != NULL) {
            sub_0209b9e0(arg->message);
            arg->message = NULL;
        }
    } else if (type == 8) {
        RevArg *arg = data->arg;

        if (arg->profiles != NULL) {
            sub_0209b9e0(arg->profiles);
            arg->profiles = NULL;
        }
    } else if (type == 9) {
        s32 i;
        SuggestArg *arg = data->arg;

        for (i = 0; i < arg->numSuggestedNicks; i++) {
            sub_0209b9e0(arg->suggestedNicks[i]);
            arg->suggestedNicks[i] = NULL;
        }
        sub_0209b9e0(arg->suggestedNicks);
        arg->suggestedNicks = NULL;
    }
    sub_0209b9e0(data->arg);
    data->arg = NULL;
    sub_0209b9e0(data);
}
