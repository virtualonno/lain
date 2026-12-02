#include <asm.h>
#include <kernel_call.inc>

	.set	noreorder
	.text
	.globl	EnterCriticalSection
EnterCriticalSection:
	SYSCALL(1)
