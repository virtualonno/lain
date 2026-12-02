#include <sys/types.h>
#include "snd_vm_int.h"
#include "vm_f.h"

void vmNoiseOff(unsigned char voice)
{
    _svm_voice[voice].keystat = KEYSTAT_OFF;
    _svm_voice[voice].vag_id = 0;
    _svm_voice[voice].pitch = 0;
}
