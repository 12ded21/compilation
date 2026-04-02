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

	# var t0

	# var t1

	# var t2

	# var t3

	# var t4

	# var t5

	# i = 0
	LOD R5,0

	# input j
	LOD R6,(R2+12)
	ITI
	LOD R6,R15

	# label L1
	STO (R2+8),R5
	STO (R2+12),R6
L1:

	# t0 = (i < j)
	LOD R5,(R2+8)
	LOD R6,(R2+12)
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JLZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t0 goto L2
	STO (R2+16),R5
	TST R5
	JEZ L2

	# output i
	LOD R7,(R2+8)
	LOD R15,R7
	OTI

	# t1 = i + 1
	LOD R8,1
	ADD R7,R8

	# i = t1
	STO (R2+20),R7

	# t2 = (t1 > 10)
	LOD R9,(R2+20)
	LOD R10,10
	SUB R9,R10
	TST R9
	LOD R3,R1+40
	JGZ R3
	LOD R9,0
	LOD R3,R1+24
	JMP R3
	LOD R9,1

	# ifz t2 goto L4
	STO (R2+8),R7
	STO (R2+24),R9
	TST R9
	JEZ L4

	# output L3
	LOD R11,L3
	LOD R15,R11
	OTS

	# goto L2
	JMP L2

	# label L4
L4:

	# goto L1
	JMP L1

	# label L2
L2:

	# output L5
	LOD R5,L5
	LOD R15,R5
	OTS

	# label L6
L6:

	# t3 = (i < j)
	LOD R5,(R2+8)
	LOD R6,(R2+12)
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JLZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t3 goto L7
	STO (R2+28),R5
	TST R5
	JEZ L7

	# output i
	LOD R7,(R2+8)
	LOD R15,R7
	OTI

	# t4 = i + 1
	LOD R8,1
	ADD R7,R8

	# i = t4
	STO (R2+32),R7

	# t5 = (t4 == 12)
	LOD R9,(R2+32)
	LOD R10,12
	SUB R9,R10
	TST R9
	LOD R3,R1+40
	JEZ R3
	LOD R9,0
	LOD R3,R1+24
	JMP R3
	LOD R9,1

	# ifz t5 goto L9
	STO (R2+8),R7
	STO (R2+36),R9
	TST R9
	JEZ L9

	# output L8
	LOD R11,L8
	LOD R15,R11
	OTS

	# goto L6
	JMP L6

	# label L9
L9:

	# goto L6
	JMP L6

	# label L7
L7:

	# output L5
	LOD R5,L5
	LOD R15,R5
	OTS

	# end
	LOD R3,(R2+4)
	LOD R2,(R2)
	JMP R3

	# tail
EXIT:
	END
L8:
	DBS 99,111,110,116,105,110,117,101,0
L5:
	DBS 10,0
L3:
	DBS 98,114,101,97,107,0
STATIC:
	DBN 0,0
STACK:
