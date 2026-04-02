	# head
	LOD R2,STACK
	STO (R2),0
	LOD R4,EXIT
	STO (R2+4),R4

	# label main
main:

	# begin int

	# var i

	# var j

	# var arr1

	# var t0

	# var t3

	# var t1

	# var t2

	# var t4

	# var t5

	# var t6

	# var t7

	# var t8

	# var t11

	# var t9

	# var t10

	# var t12

	# var t13

	# var t14

	# input i
	LOD R5,(R2+8)
	ITI
	LOD R5,R15

	# j = 0
	LOD R6,0

	# label L1
	STO (R2+8),R5
	STO (R2+12),R6
L1:

	# t0 = (j < 10)
	LOD R5,(R2+12)
	LOD R6,10
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JLZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t0 goto L2
	STO (R2+56),R5
	TST R5
	JEZ L2

	# t3 = & arr1
	LOD R7,(R2+60)
	LOD R7,R2
	LOD R4,16
	ADD R7,R4

	# t1 = 0
	LOD R8,0

	# t2 = j * 1
	LOD R9,(R2+12)
	LOD R10,1
	MUL R9,R10

	# t1 = t1 + t2
	STO (R2+64),R8
	STO (R2+68),R9
	ADD R8,R9

	# t4 = t1 * 4
	STO (R2+64),R8
	LOD R11,4
	MUL R8,R11

	# t5 = t3 + t4
	STO (R2+60),R7
	STO (R2+72),R8
	ADD R7,R8

	# * t5 = i
	STO (R2+76),R7
	LOD R12,(R2+8)
	STO (R7+0),R12

	# nop

	# j = j + 1
	LOD R5,(R2+12)
	LOD R6,1
	ADD R5,R6

	# goto L1
	STO (R2+12),R5
	JMP L1

	# label L2
L2:

	# goto L4
	JMP L4

	# nop

	# label L4
L4:

	# label L5
L5:

	# t7 = (j > 0)
	LOD R5,(R2+12)
	LOD R6,0
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JGZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t7 goto L6
	STO (R2+84),R5
	TST R5
	JEZ L6

	# t8 = j - 1
	LOD R7,(R2+12)
	LOD R8,1
	SUB R7,R8

	# j = t8
	STO (R2+88),R7

	# t11 = & arr1
	LOD R9,(R2+92)
	LOD R9,R2
	LOD R4,16
	ADD R9,R4

	# t9 = 0

	# t10 = t8 * 1
	LOD R10,(R2+88)
	MUL R10,R8

	# t9 = t9 + t10
	STO (R2+96),R6
	STO (R2+100),R10
	ADD R6,R10

	# t12 = t9 * 4
	STO (R2+96),R6
	LOD R11,4
	MUL R6,R11

	# t13 = t11 + t12
	STO (R2+92),R9
	STO (R2+104),R6
	ADD R9,R6

	# t14 = * t13
	LOD R12,(R2+112)
	STO (R2+108),R9
	LOD R12,(R9+0)

	# i = t14
	STO (R2+112),R12

	# output i
	STO (R2+8),R12
	LOD R15,R12
	OTI

	# goto L5
	STO (R2+12),R7
	JMP L5

	# label L6
L6:

	# output L3
	LOD R5,L3
	LOD R15,R5
	OTS

	# end
	LOD R3,(R2+4)
	LOD R2,(R2)
	JMP R3

	# tail
EXIT:
	END
L3:
	DBS 10,0
STATIC:
	DBN 0,0
STACK:
