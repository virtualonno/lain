#include <sys/types.h>
#include <stdio.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>

void GsSetLightMode(int mode)
{
    switch (mode) {
    case 0:
        GsLIGHT_MODE = 0;
        break;
    case 1:
        GsLIGHT_MODE = mode;
        break;
    case 2:
        GsLIGHT_MODE = mode;
        break;
    case 3:
        GsLIGHT_MODE = mode;
        break;
    default:
        printf("not supported light mode %d\n", mode);
        break;
    }
}
