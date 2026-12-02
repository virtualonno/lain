#include "spu_int.h"

SpuIRQCallbackProc SpuSetIRQCallback(SpuIRQCallbackProc callback)
{
    SpuIRQCallbackProc previous = _spu_IRQCallback;

    if (callback != previous) {
        _spu_IRQCallback = callback;
        _SpuCallback(callback);
    }
    return previous;
}
