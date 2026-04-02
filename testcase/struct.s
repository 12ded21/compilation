	# head
	LOD R2,STACK
	STO (R2),0
	LOD R4,EXIT
	STO (R2+4),R4

	# struct student

	# label main
main:

	# begin int

	# var i

	# var j

	# var k

	# var zs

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

	# input i
	LOD R5,(R2+8)
	ITI
	LOD R5,R15

	# input j
	LOD R6,(R2+12)
	ITI
	LOD R6,R15

	# input k
	LOD R7,(R2+16)
	ITI
	LOD R7,R15

	# t1 = & zs
	LOD R8,(R2+36)
	LOD R8,R2
	LOD R4,20
	ADD R8,R4

	# t0 = t1 + 0
	STO (R2+36),R8
	LOD R9,0
	ADD R8,R9

	# * t0 = i
	STO (R2+32),R8
	STO (R2+8),R5
	STO (R8+0),R5
	STO (R2+12),R6
	STO (R2+16),R7

	# t3 = & zs
	LOD R5,(R2+44)
	LOD R5,R2
	LOD R4,20
	ADD R5,R4

	# t2 = t3 + 4
	STO (R2+44),R5
	LOD R6,4
	ADD R5,R6

	# * t2 = j
	STO (R2+40),R5
	LOD R7,(R2+12)
	STO (R5+0),R7

	# t5 = & zs
	LOD R5,(R2+52)
	LOD R5,R2
	LOD R4,20
	ADD R5,R4

	# t4 = t5 + 8
	STO (R2+52),R5
	LOD R6,8
	ADD R5,R6

	# * t4 = k
	STO (R2+48),R5
	LOD R7,(R2+16)
	STO (R5+0),R7

	# goto L2
	JMP L2

	# output L1
	LOD R5,L1
	LOD R15,R5
	OTS

	# label L2
L2:

	# t7 = & zs
	LOD R5,(R2+60)
	LOD R5,R2
	LOD R4,20
	ADD R5,R4

	# t6 = t7 + 8
	STO (R2+60),R5
	LOD R6,8
	ADD R5,R6

	# t8 = * t6
	LOD R7,(R2+64)
	STO (R2+56),R5
	LOD R7,(R5+0)

	# t9 = t8 + 100
	STO (R2+64),R7
	LOD R8,100
	ADD R7,R8

	# i = t9
	STO (R2+68),R7

	# t11 = & zs
	LOD R9,(R2+76)
	LOD R9,R2
	LOD R4,20
	ADD R9,R4

	# t10 = t11 + 4
	STO (R2+76),R9
	LOD R10,4
	ADD R9,R10

	# t12 = * t10
	LOD R11,(R2+80)
	STO (R2+72),R9
	LOD R11,(R9+0)

	# t13 = t12 + 200
	STO (R2+80),R11
	LOD R12,200
	ADD R11,R12

	# j = t13
	STO (R2+84),R11

	# t15 = & zs
	LOD R13,(R2+92)
	LOD R13,R2
	LOD R4,20
	ADD R13,R4

	# t14 = t15 + 0
	STO (R2+92),R13
	LOD R14,0
	ADD R13,R14

	# t16 = * t14
	LOD R15,(R2+96)
	STO (R2+88),R13
	LOD R15,(R13+0)

	# t17 = t16 + 300
	STO (R2+96),R15
	LOD R5,300
	ADD R15,R5

	# k = t17
	STO (R2+100),R15

	# goto L3
	LOD R4,STATIC
	STO (R4+0),R5
	STO (R2+8),R7
	STO (R2+12),R11
	STO (R2+16),R15
	JMP L3

	# output L1
	LOD R5,L1
	LOD R15,R5
	OTS

	# label L3
	LOD R4,STATIC
	STO (R4+0),R5
L3:

	# output i
	LOD R5,(R2+8)
	LOD R15,R5
	OTI

	# output j
	LOD R6,(R2+12)
	LOD R15,R6
	OTI

	# output k
	LOD R7,(R2+16)
	LOD R15,R7
	OTI

	# output L1
	LOD R8,L1
	LOD R15,R8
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
