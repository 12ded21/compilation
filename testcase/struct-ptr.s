	# head
	LOD R2,STACK
	STO (R2),0
	LOD R4,EXIT
	STO (R2+4),R4

	# struct student

	# struct group

	# struct class

	# label main
main:

	# begin int

	# var i

	# var j

	# var pi

	# var a

	# var b

	# var pc

	# var c1

	# var t14

	# var t6

	# var t0

	# var t1

	# var t2

	# var t3

	# var t4

	# var t5

	# var t7

	# var t8

	# var t9

	# var t10

	# var t11

	# var t12

	# var t26

	# var t21

	# var t15

	# var t16

	# var t17

	# var t18

	# var t19

	# var t20

	# var t22

	# var t23

	# var t24

	# var t25

	# var t27

	# var t28

	# var t29

	# var t30

	# t1 = & c1
	LOD R5,(R2+5592)
	LOD R5,R2
	LOD R4,26
	ADD R5,R4

	# t0 = t1 + 14
	STO (R2+5592),R5
	LOD R6,14
	ADD R5,R6

	# nop

	# nop

	# nop

	# nop

	# t5 = t0 + 1108
	STO (R2+5588),R5
	LOD R7,1108
	ADD R5,R7

	# t6 = t5 + 14
	STO (R2+5608),R5
	ADD R5,R6

	# nop

	# nop

	# nop

	# nop

	# t10 = t6 + 162
	STO (R2+5584),R5
	LOD R8,162
	ADD R5,R8

	# t14 = t10 + 0
	STO (R2+5624),R5
	LOD R9,0
	ADD R5,R9

	# t12 = & c1
	LOD R10,(R2+5632)
	LOD R10,R2
	LOD R4,26
	ADD R10,R4

	# t11 = t12 + 0
	STO (R2+5632),R10
	ADD R10,R9

	# * t14 = t11
	STO (R2+5580),R5
	STO (R2+5628),R10
	STO (R5+0),R10

	# t16 = & c1
	LOD R5,(R2+5648)
	LOD R5,R2
	LOD R4,26
	ADD R5,R4

	# t15 = t16 + 14
	STO (R2+5648),R5
	LOD R6,14
	ADD R5,R6

	# nop

	# nop

	# nop

	# nop

	# t20 = t15 + 1108
	STO (R2+5644),R5
	LOD R7,1108
	ADD R5,R7

	# t21 = t20 + 14
	STO (R2+5664),R5
	ADD R5,R6

	# nop

	# nop

	# nop

	# nop

	# t25 = t21 + 162
	STO (R2+5640),R5
	LOD R8,162
	ADD R5,R8

	# t26 = t25 + 0
	STO (R2+5680),R5
	LOD R9,0
	ADD R5,R9

	# t27 = * t26
	LOD R10,(R2+5684)
	STO (R2+5636),R5
	LOD R10,(R5+0)

	# pi = t27
	STO (R2+5684),R10

	# * pi = 999
	STO (R2+16),R10
	LOD R11,999
	STO (R10+0),R11

	# t29 = & c1
	LOD R5,(R2+5692)
	LOD R5,R2
	LOD R4,26
	ADD R5,R4

	# t28 = t29 + 0
	STO (R2+5692),R5
	LOD R6,0
	ADD R5,R6

	# t30 = * t28
	LOD R7,(R2+5696)
	STO (R2+5688),R5
	LOD R7,(R5+0)

	# i = t30
	STO (R2+5696),R7

	# output i
	STO (R2+8),R7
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
