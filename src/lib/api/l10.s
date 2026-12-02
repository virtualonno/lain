#include <asm.h>
#include <kernel_call.inc>

	.set	noreorder
	.text
	.globl	ChangeClearRCnt
ChangeClearRCnt:
	KERNEL_JUMP(0xc0, 10)
