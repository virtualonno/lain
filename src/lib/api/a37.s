#include <asm.h>
#include <kernel_call.inc>

	.set	noreorder
	.text
	.globl	ExitCriticalSection
ExitCriticalSection:
	SYSCALL(2)
