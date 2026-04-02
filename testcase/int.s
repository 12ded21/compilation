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

	# var t0

	# var t1

	# var t2

	# input a
	LOD R5,(R2+8)
	ITI
	LOD R5,R15

	# t0 = a + 10
	STO (R2+8),R5
	LOD R6,10
	ADD R5,R6

	# b = t0
	STO (R2+24),R5

	# t1 = t0 - 20
	LOD R7,(R2+24)
	LOD R8,20
	SUB R7,R8

	# c = t1
	STO (R2+28),R7

	# t2 = t1 * 30
	LOD R9,(R2+28)
	LOD R10,30
	MUL R9,R10

	# d = t2
	STO (R2+32),R9

	# output a
	LOD R11,(R2+8)
	LOD R15,R11
	OTI

	# output b
	STO (R2+12),R5
	LOD R15,R5
	OTI

	# output c
	STO (R2+16),R7
	LOD R15,R7
	OTI

	# output d
	STO (R2+20),R9
	LOD R15,R9
	OTI

	# output L1
	LOD R12,L1
	LOD R15,R12
	OTS

	# end
	LOD R3,(R2+4)
	LOD R2,(R2)
	JMP R3

	# tail
EXIT:
	END
L1:
	DBS 10,0
STATIC:
	DBN 0,0
STACK:
