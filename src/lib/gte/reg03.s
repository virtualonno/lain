	opt	c+,at-,m-
#include <gtereg.h>

	xdef	SetVertex0
	xdef	SetVertex1
	xdef	SetVertex2
	xdef	SetVertexTri
	xdef	SetRGBfifo
	xdef	SetIR123
	xdef	SetIR0
	xdef	SetSZfifo3
	xdef	SetSZfifo4
	xdef	SetSXSYfifo
	xdef	SetRii
	xdef	SetMAC123
	xdef	SetData32
	xdef	SetDQA
	xdef	SetDQB

	section	.text

SetVertex0:
	lwc2	C2_VXY0,0(a0)
	lwc2	C2_VZ0,4(a0)
	jr	ra
	nop

SetVertex1:
	lwc2	C2_VXY1,0(a0)
	lwc2	C2_VZ1,4(a0)
	jr	ra
	nop

SetVertex2:
	lwc2	C2_VXY2,0(a0)
	lwc2	C2_VZ2,4(a0)
	jr	ra
	nop

SetVertexTri:
	lwc2	C2_VXY0,0(a0)
	lwc2	C2_VZ0,4(a0)
	lwc2	C2_VXY1,0(a1)
	lwc2	C2_VZ1,4(a1)
	lwc2	C2_VXY2,0(a2)
	lwc2	C2_VZ2,4(a2)
	jr	ra
	nop

SetRGBfifo:
	lwc2	C2_RGB0,0(a0)
	lwc2	C2_RGB1,0(a1)
	lwc2	C2_RGB2,0(a2)
	jr	ra
	nop

SetIR123:
	mtc2	a0,C2_IR1
	mtc2	a1,C2_IR2
	mtc2	a2,C2_IR3
	jr	ra
	nop

SetIR0:
	mtc2	a0,C2_IR0
	jr	ra
	nop

SetSZfifo3:
	mtc2	a0,C2_SZ1
	mtc2	a1,C2_SZ2
	mtc2	a2,C2_SZ3
	jr	ra
	nop

SetSZfifo4:
	mtc2	a0,C2_SZ0
	mtc2	a1,C2_SZ1
	mtc2	a2,C2_SZ2
	mtc2	a3,C2_SZ3
	jr	ra
	nop

SetSXSYfifo:
	mtc2	a0,C2_SXY0
	mtc2	a1,C2_SXY1
	mtc2	a2,C2_SXY2
	jr	ra
	nop

SetRii:
	ctc2	a0,C2_R11R12
	ctc2	a1,C2_R22R23
	ctc2	a2,C2_R33
	jr	ra
	nop

SetMAC123:
	mtc2	a0,C2_MAC1
	mtc2	a1,C2_MAC2
	mtc2	a2,C2_MAC3
	jr	ra
	nop

SetData32:
	mtc2	a0,C2_LZCS
	jr	ra
	nop

SetDQA:
	ctc2	a0,C2_DQA
	jr	ra
	nop

SetDQB:
	ctc2	a0,C2_DQB
	jr	ra
	nop
