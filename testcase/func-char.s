	# head
	LOD R2,STACK
	STO (R2),0
	LOD R4,EXIT
	STO (R2+4),R4

	# var i

	# label main
main:

	# begin int

	# var a

	# var b

	# var c

	# var t0

	# var t1

	# input a
	LDC R5,(R2+8)
	ITC
	LOD R5,R15

	# input b
	LDC R6,(R2+9)
	ITC
	LOD R6,R15

	# actual b
	STC (R2+9),R6
	STO (R2+19),R6

	# actual a
	STC (R2+8),R5
	STO (R2+20),R5

	# t0 = call max
	STO (R2+21),R2
	LOD R4,R1+32
	STO (R2+25),R4
	LOD R2,R2+21
	JMP max
	LOD R5,(R2+11)
	LOD R5,R4

	# c = t0
	STO (R2+11),R5

	# output c
	STC (R2+10),R5
	LOD R15,R5
	OTC

	# output L1
	LOD R6,L1
	LOD R15,R6
	OTS

	# nop

	# i = i + 1
	LOD R4,STATIC
	LDC R7,(R4+0)
	LOD R8,1
	ADD R7,R8

	# output i
	LOD R4,STATIC
	STC (R4+0),R7
	LOD R15,R7
	OTC

	# output L2
	LOD R9,L2
	LOD R15,R9
	OTS

	# end
	LOD R3,(R2+4)
	LOD R2,(R2)
	JMP R3

	# label max
max:

	# begin char

	# formal x

	# formal y

	# var t2

	# t2 = (x > y)
	LDC R5,(R2-1)
	LDC R6,(R2-2)
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JGZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t2 goto L3
	STC (R2+8),R5
	TST R5
	JEZ L3

	# i = x
	LDC R7,(R2-1)

	# goto L4
	LOD R4,STATIC
	STC (R4+0),R7
	JMP L4

	# label L3
L3:

	# i = y
	LDC R5,(R2-2)

	# label L4
	LOD R4,STATIC
	STC (R4+0),R5
L4:

	# return i
	LOD R4,STATIC
	LDC R4,(R4+0)
	LOD R3,(R2+4)
	LOD R2,(R2)
	JMP R3

	# end
	LOD R3,(R2+4)
	LOD R2,(R2)
	JMP R3

	# tail
EXIT:
	END
L2:
	DBS 10,0
L1:
	DBS 32,0
STATIC:
	DBN 0,1
STACK:
