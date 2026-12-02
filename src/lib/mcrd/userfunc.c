/* Small stack of VSync-stepped user callbacks for LIBMCRD. */
#include <sys/types.h>
#include <stdio.h>
#include "mcrd_int.h"

#define USERFUNC_STACK_MAX 4
#define USERFUNC_WORK_WORDS 4

static long stackTop = -1;
static long work[USERFUNC_STACK_MAX][USERFUNC_WORK_WORDS];
static long (*funcs[USERFUNC_STACK_MAX])(long *step);

void UserFuncInit(void)
{
    stackTop = -1;
}

void UserFuncOpen(long (*func)(long *step))
{
    int i;

    if (stackTop + 1 >= USERFUNC_STACK_MAX) {
        printf("libmcrd: event overflow\n");
        return;
    }
    stackTop++;
    funcs[stackTop] = func;
    for (i = USERFUNC_WORK_WORDS - 1; i >= 0; i--) {
        work[stackTop][i] = 0;
    }
}

void UserFuncExecute(void)
{
    if (stackTop < 0) {
        return;
    }
    if (funcs[stackTop](work[stackTop]) != 0) {
        stackTop--;
    }
}

long UserFuncComplete(void)
{
    return stackTop < 0;
}
