	# head
	LOD R2,STACK
	STO (R2),0
	LOD R4,EXIT
	STO (R2+4),R4

	# label main
main:

	# begin int

	# var a

	# var pa

	# var b

	# var c

	# var d

	# var ptr

	# var t0

	# input d
	LDC R5,(R2+15)
	ITC
	LOD R5,R15

	# c = c
	LOD R6,99

	# b = b
	LOD R7,98

	# input a
	LDC R8,(R2+8)
	ITC
	LOD R8,R15

	# goto L2
	STC (R2+15),R5
	STC (R2+14),R6
	STC (R2+13),R7
	STC (R2+8),R8
	JMP L2

	# output L1
	LOD R9,L1
	LOD R15,R9
	OTS

	# label L2
L2:

	# output a
	LDC R5,(R2+8)
	LOD R15,R5
	OTC

	# output b
	LDC R6,(R2+13)
	LOD R15,R6
	OTC

	# output c
	LDC R7,(R2+14)
	LOD R15,R7
	OTC

	# output d
	LDC R8,(R2+15)
	LOD R15,R8
	OTC

	# output L1
	LOD R9,L1
	LOD R15,R9
	OTS

	# t0 = & a
	LOD R10,(R2+20)
	LOD R10,R2
	LOD R4,8
	ADD R10,R4

	# pa = t0
	STO (R2+20),R10

	# * pa = A
	STO (R2+9),R10
	LOD R11,65
	STC (R10+0),R11

	# output a
	LDC R5,(R2+8)
	LOD R15,R5
	OTC

	# ptr = pa
	LOD R6,(R2+9)

	# * ptr = B
	STO (R2+16),R6
	LOD R7,66
	STC (R6+0),R7

	# output a
	LDC R5,(R2+8)
	LOD R15,R5
	OTC

	# output L1
	LOD R6,L1
	LOD R15,R6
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
