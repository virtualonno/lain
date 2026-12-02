#include <sys/types.h>
#include "snd_vm_int.h"

void _SsVmDamperOn(void)
{
    _svm_damper = 2;
}
