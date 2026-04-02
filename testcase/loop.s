	# head
	LOD R2,STACK
	STO (R2),0
	LOD R4,EXIT
	STO (R2+4),R4

	# label main
main:

	# begin int

	# var a

	# var b

	# var c

	# var d

	# var e

	# var i

	# var j

	# var k

	# var t0

	# var t1

	# var t2

	# var t3

	# var t4

	# var t5

	# var t6

	# var t7

	# var t8

	# var t9

	# var t10

	# var t11

	# var t12

	# var t13

	# var t14

	# var t15

	# input a
	LOD R5,(R2+8)
	ITI
	LOD R5,R15

	# input b
	LOD R6,(R2+12)
	ITI
	LOD R6,R15

	# input c
	LOD R7,(R2+16)
	ITI
	LOD R7,R15

	# j = 5
	LOD R8,5

	# t2 = b * c
	STO (R2+12),R6
	STO (R2+16),R7
	MUL R6,R7

	# t3 = a + t2
	STO (R2+8),R5
	STO (R2+48),R6
	ADD R5,R6

	# t4 = a + c
	LOD R9,(R2+8)
	ADD R9,R7

	# t5 = t4 / b
	STO (R2+56),R9
	LOD R10,(R2+12)
	DIV R9,R10

	# t6 = t3 - t5
	STO (R2+52),R5
	STO (R2+60),R9
	SUB R5,R9

	# t7 = t6 + 9
	STO (R2+64),R5
	LOD R11,9
	ADD R5,R11

	# d = t7
	STO (R2+68),R5

	# t10 = c - a
	LOD R12,(R2+8)
	SUB R7,R12

	# t11 = t10 / b
	STO (R2+80),R7
	DIV R7,R10

	# nop

	# t12 = t3 - t11
	LOD R13,(R2+52)
	STO (R2+84),R7
	SUB R13,R7

	# t13 = t12 + 9
	STO (R2+88),R13
	ADD R13,R11

	# e = t13
	STO (R2+92),R13

	# label L1
	STO (R2+20),R5
	STO (R2+32),R8
	STO (R2+24),R13
L1:

	# t0 = (j > 0)
	LOD R5,(R2+32)
	LOD R6,0
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JGZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t0 goto L2
	STO (R2+40),R5
	TST R5
	JEZ L2

	# output j
	LOD R7,(R2+32)
	LOD R15,R7
	OTI

	# i = 9
	LOD R8,9

	# nop

	# nop

	# nop

	# nop

	# nop

	# nop

	# nop

	# nop

	# nop

	# nop

	# nop

	# nop

	# nop

	# label L3
	STO (R2+28),R8
L3:

	# t1 = (i > 0)
	LOD R5,(R2+28)
	LOD R6,0
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JGZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t1 goto L4
	STO (R2+44),R5
	TST R5
	JEZ L4

	# output i
	LOD R7,(R2+28)
	LOD R15,R7
	OTI

	# nop

	# nop

	# nop

	# nop

	# nop

	# nop

	# nop

	# nop

	# nop

	# nop

	# nop

	# nop

	# nop

	# nop

	# nop

	# i = i - 1
	LOD R8,1
	SUB R7,R8

	# goto L3
	STO (R2+28),R7
	JMP L3

	# label L4
L4:

	# nop

	# j = j - 1
	LOD R5,(R2+32)
	LOD R6,1
	SUB R5,R6

	# output L5
	LOD R7,L5
	LOD R15,R7
	OTS

	# goto L1
	STO (R2+32),R5
	JMP L1

	# label L2
L2:

	# output L6
	LOD R5,L6
	LOD R15,R5
	OTS

	# output d
	LOD R6,(R2+20)
	LOD R15,R6
	OTI

	# output L5
	LOD R7,L5
	LOD R15,R7
	OTS

	# output e
	LOD R8,(R2+24)
	LOD R15,R8
	OTI

	# output L6
	LOD R15,R5
	OTS

	# end
	LOD R3,(R2+4)
	LOD R2,(R2)
	JMP R3

	# tail
EXIT:
	END
L6:
	DBS 10,0
L5:
	DBS 32,0
STATIC:
	DBN 0,0
STACK:
