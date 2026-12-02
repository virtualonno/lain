#include <asm.h>
#include <kernel_call.inc>

	.set	noreorder
	.text
	.globl	ResetEntryInt
ResetEntryInt:
	KERNEL_JUMP(0xb0, 24)
