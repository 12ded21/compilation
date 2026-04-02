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

	# var sumd

	# var sume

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

	# var t16

	# var t17

	# var t18

	# var t19

	# var t20

	# nop

	# nop

	# nop

	# sumd = 0
	LOD R5,0

	# sume = 0
	LOD R6,0

	# k = 12
	LOD R7,12

	# nop

	# nop

	# nop

	# nop

	# nop

	# t8 = 14
	LOD R8,14

	# nop

	# nop

	# nop

	# nop

	# t14 = 19
	LOD R9,19

	# label L1
	STO (R2+28),R5
	STO (R2+32),R6
	STO (R2+44),R7
	STO (R2+80),R8
	STO (R2+104),R9
L1:

	# t0 = (k > 0)
	LOD R5,(R2+44)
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
	STO (R2+48),R5
	TST R5
	JEZ L2

	# j = 15
	LOD R7,15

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
	STO (R2+40),R7
L3:

	# t1 = (j > 0)
	LOD R5,(R2+40)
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
	STO (R2+52),R5
	TST R5
	JEZ L4

	# i = 18
	LOD R7,18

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

	# label L5
	STO (R2+36),R7
L5:

	# t2 = (i > 0)
	LOD R5,(R2+36)
	LOD R6,0
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JGZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t2 goto L6
	STO (R2+56),R5
	TST R5
	JEZ L6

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

	# sumd = sumd + t8
	LOD R7,(R2+28)
	LOD R8,(R2+80)
	ADD R7,R8

	# t16 = sume + t14
	LOD R9,(R2+32)
	LOD R10,(R2+104)
	ADD R9,R10

	# t17 = t16 + t8
	STO (R2+112),R9
	ADD R9,R8

	# sume = t17
	STO (R2+116),R9

	# nop

	# i = i - 1
	LOD R11,(R2+36)
	LOD R12,1
	SUB R11,R12

	# goto L5
	STO (R2+28),R7
	STO (R2+32),R9
	STO (R2+36),R11
	JMP L5

	# label L6
L6:

	# nop

	# j = j - 1
	LOD R5,(R2+40)
	LOD R6,1
	SUB R5,R6

	# goto L3
	STO (R2+40),R5
	JMP L3

	# label L4
L4:

	# nop

	# k = k - 1
	LOD R5,(R2+44)
	LOD R6,1
	SUB R5,R6

	# goto L1
	STO (R2+44),R5
	JMP L1

	# label L2
L2:

	# output sumd
	LOD R5,(R2+28)
	LOD R15,R5
	OTI

	# output L7
	LOD R6,L7
	LOD R15,R6
	OTS

	# output sume
	LOD R7,(R2+32)
	LOD R15,R7
	OTI

	# output L8
	LOD R8,L8
	LOD R15,R8
	OTS

	# end
	LOD R3,(R2+4)
	LOD R2,(R2)
	JMP R3

	# tail
EXIT:
	END
L8:
	DBS 10,0
L7:
	DBS 32,0
STATIC:
	DBN 0,0
STACK:
