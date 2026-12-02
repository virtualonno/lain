#include <sys/types.h>
#include "snd_vm_int.h"

void _SsVmDamperOff(void)
{
    _svm_damper = 0;
}
