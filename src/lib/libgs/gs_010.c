#include <sys/types.h>
#include <libgte.h>
#include <libgpu.h>
#include <libgs.h>
#include "libgs_int.h"

void GsSwapDispBuff(void)
{
    u_long cnt;

    GsDISPENV.disp.x = PSDOFSX[PSDIDX];
    GsDISPENV.disp.y = PSDOFSY[PSDIDX];
    PutDispEnv(&GsDISPENV);
    SetDispMask(1);
    cnt = ++PSDCNT;
    if (cnt == 0) {
        cnt = 1;
    }
    PSDCNT = cnt;
    PSDIDX = !PSDIDX;
    GsSetDrawBuffClip();
    GsSetDrawBuffOffset();
}
