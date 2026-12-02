#include <asm.h>
#include <kernel_call.inc>

	.set	noreorder
	.text
	.globl	SysEnqIntRP
SysEnqIntRP:
	KERNEL_JUMP(0xc0, 2)
