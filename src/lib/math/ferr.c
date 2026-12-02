#include <sys/types.h>
#include <kernel.h>
#include <libapi.h>
#include "math_int.h"

#define MATH_EDOM   33
#define MATH_ERANGE 34

/* 8 bytes of the module's data; nothing reads them. */
static unsigned char ferrData[] = { 0x50, 0x73, 0x0b, 0x25, 0x9b, 0x53, 0x43, 0x00 };

int math_errno = 0;
int math_err_point = 0;

int _err_math(int error, int operation)
{
    math_errno = error;
    math_err_point = operation;
    switch (error) {
    case MATH_EDOM:
        DeliverEvent(SwMATH, EvSpEDOM);
        break;
    case MATH_ERANGE:
        DeliverEvent(SwMATH, EvSpERANGE);
        break;
    }
    return 0;
}
