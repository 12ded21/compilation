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

	# var arr2

	# var arr3

	# var t2

	# var t0

	# var t1

	# var t3

	# var t4

	# var t15

	# var t12

	# var t13

	# var t14

	# var t16

	# var t17

	# var t7

	# var t5

	# var t6

	# var t8

	# var t9

	# var t10

	# var t11

	# var t30

	# var t26

	# var t27

	# var t28

	# var t29

	# var t31

	# var t32

	# var t21

	# var t18

	# var t19

	# var t20

	# var t22

	# var t23

	# var t24

	# var t25

	# var t37

	# var t33

	# var t34

	# var t35

	# var t36

	# var t38

	# var t39

	# var t40

	# input i
	LOD R5,(R2+8)
	ITI
	LOD R5,R15

	# t2 = & arr1
	LOD R6,(R2+24856)
	LOD R6,R2
	LOD R4,16
	ADD R6,R4

	# t0 = 0
	LOD R7,0

	# nop

	# t0 = t0 + 6
	STO (R2+24860),R7
	LOD R8,6
	ADD R7,R8

	# t3 = t0 * 4
	STO (R2+24860),R7
	LOD R9,4
	MUL R7,R9

	# t4 = t2 + t3
	STO (R2+24856),R6
	STO (R2+24868),R7
	ADD R6,R7

	# * t4 = i
	STO (R2+24872),R6
	STO (R2+8),R5
	STO (R6+0),R5

	# t15 = & arr2
	LOD R5,(R2+24876)
	LOD R5,R2
	LOD R4,56
	ADD R5,R4

	# t12 = 0
	LOD R6,0

	# nop

	# t12 = t12 + 6
	STO (R2+24880),R6
	LOD R7,6
	ADD R6,R7

	# nop

	# t12 = t12 + 60
	STO (R2+24880),R6
	LOD R8,60
	ADD R6,R8

	# t16 = t12 * 4
	STO (R2+24880),R6
	LOD R9,4
	MUL R6,R9

	# t17 = t15 + t16
	STO (R2+24876),R5
	STO (R2+24892),R6
	ADD R5,R6

	# t7 = & arr1
	LOD R10,(R2+24900)
	LOD R10,R2
	LOD R4,16
	ADD R10,R4

	# t5 = 0
	LOD R11,0

	# nop

	# t5 = t5 + 6
	STO (R2+24904),R11
	ADD R11,R7

	# t8 = t5 * 4
	STO (R2+24904),R11
	MUL R11,R9

	# t9 = t7 + t8
	STO (R2+24900),R10
	STO (R2+24912),R11
	ADD R10,R11

	# t10 = * t9
	LOD R12,(R2+24920)
	STO (R2+24916),R10
	LOD R12,(R10+0)

	# t11 = t10 + 6
	STO (R2+24920),R12
	ADD R12,R7

	# * t17 = t11
	STO (R2+24896),R5
	STO (R2+24924),R12
	STO (R5+0),R12

	# t30 = & arr3
	LOD R5,(R2+24928)
	LOD R5,R2
	LOD R4,856
	ADD R5,R4

	# t26 = 0
	LOD R6,0

	# nop

	# t26 = t26 + 6
	STO (R2+24932),R6
	LOD R7,6
	ADD R6,R7

	# nop

	# t26 = t26 + 60
	STO (R2+24932),R6
	LOD R8,60
	ADD R6,R8

	# nop

	# t26 = t26 + 1200
	STO (R2+24932),R6
	LOD R9,1200
	ADD R6,R9

	# t31 = t26 * 4
	STO (R2+24932),R6
	LOD R10,4
	MUL R6,R10

	# t32 = t30 + t31
	STO (R2+24928),R5
	STO (R2+24948),R6
	ADD R5,R6

	# t21 = & arr2
	LOD R11,(R2+24956)
	LOD R11,R2
	LOD R4,56
	ADD R11,R4

	# t18 = 0
	LOD R12,0

	# nop

	# t18 = t18 + 6
	STO (R2+24960),R12
	ADD R12,R7

	# nop

	# t18 = t18 + 60
	STO (R2+24960),R12
	ADD R12,R8

	# t22 = t18 * 4
	STO (R2+24960),R12
	MUL R12,R10

	# t23 = t21 + t22
	STO (R2+24956),R11
	STO (R2+24972),R12
	ADD R11,R12

	# t24 = * t23
	LOD R13,(R2+24980)
	STO (R2+24976),R11
	LOD R13,(R11+0)

	# t25 = t24 + 6
	STO (R2+24980),R13
	ADD R13,R7

	# * t32 = t25
	STO (R2+24952),R5
	STO (R2+24984),R13
	STO (R5+0),R13

	# goto L2
	JMP L2

	# output L1
	LOD R5,L1
	LOD R15,R5
	OTS

	# label L2
L2:

	# t37 = & arr3
	LOD R5,(R2+24988)
	LOD R5,R2
	LOD R4,856
	ADD R5,R4

	# t33 = 0
	LOD R6,0

	# nop

	# t33 = t33 + 6
	STO (R2+24992),R6
	LOD R7,6
	ADD R6,R7

	# nop

	# t33 = t33 + 60
	STO (R2+24992),R6
	LOD R8,60
	ADD R6,R8

	# nop

	# t33 = t33 + 1200
	STO (R2+24992),R6
	LOD R9,1200
	ADD R6,R9

	# t38 = t33 * 4
	STO (R2+24992),R6
	LOD R10,4
	MUL R6,R10

	# t39 = t37 + t38
	STO (R2+24988),R5
	STO (R2+25008),R6
	ADD R5,R6

	# t40 = * t39
	LOD R11,(R2+25016)
	STO (R2+25012),R5
	LOD R11,(R5+0)

	# j = t40
	STO (R2+25016),R11

	# output j
	STO (R2+12),R11
	LOD R15,R11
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
