#include <asm.h>
#include <kernel_call.inc>

	.set	noreorder
	.text
	.globl	open
open:
	KERNEL_JUMP(0xb0, 50)
