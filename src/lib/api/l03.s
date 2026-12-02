#include <asm.h>
#include <kernel_call.inc>

	.set	noreorder
	.text
	.globl	SysDeqIntRP
SysDeqIntRP:
	KERNEL_JUMP(0xc0, 3)
