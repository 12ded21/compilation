	# head
	LOD R2,STACK
	STO (R2),0
	LOD R4,EXIT
	STO (R2+4),R4

	# label main
main:

	# begin

	# var i

	# var j

	# var b

	# var arr1

	# arr1 = & arr1
	LOD R5,(R2+20)
	LOD R5,R2
	LOD R4,20
	ADD R5,R4

	# arr1 = arr1 + 4
	STO (R2+20),R5
	LOD R6,4
	ADD R5,R6

	# var arr3

	# arr3 = & arr3
	LOD R7,(R2+64)
	LOD R7,R2
	LOD R4,64
	ADD R7,R4

	# arr3 = arr3 + 4
	STO (R2+64),R7
	ADD R7,R6

	# input i
	LOD R8,(R2+8)
	ITI
	LOD R8,R15

	# var t0

	# t0 = 0
	LOD R9,0

	# var t1

	# t1 = 6 * 1
	LOD R10,6
	LOD R11,1
	MUL R10,R11

	# t0 = t0 + t1
	STO (R2+2984),R9
	STO (R2+2988),R10
	ADD R9,R10

	# var t3

	# t3 = t0 * 4
	STO (R2+2984),R9
	MUL R9,R6

	# var t2

	# t2 = arr1 + t3
	STO (R2+20),R5
	STO (R2+2992),R9
	ADD R5,R9

	# * t2 = i
	STO (R2+2996),R5
	STO (R2+8),R8
	STO (R5+0),R8

	# b = i
	LOD R5,(R2+8)

	# var t10

	# t10 = 0
	LOD R6,0

	# var t11

	# t11 = 5 * 1
	LOD R7,5
	LOD R8,1
	MUL R7,R8

	# t10 = t10 + t11
	STO (R2+3000),R6
	STO (R2+3004),R7
	ADD R6,R7

	# var t12

	# t12 = 1 * 9
	LOD R9,9
	MUL R8,R9

	# t10 = t10 + t12
	STO (R2+3000),R6
	STO (R2+3008),R8
	ADD R6,R8

	# var t13

	# t13 = 0 * 81
	LOD R10,0
	LOD R11,81
	MUL R10,R11

	# t10 = t10 + t13
	STO (R2+3000),R6
	STO (R2+3012),R10
	ADD R6,R10

	# var t15

	# t15 = t10 * 4
	STO (R2+3000),R6
	LOD R12,4
	MUL R6,R12

	# var t14

	# t14 = arr3 + t15
	LOD R13,(R2+64)
	STO (R2+3016),R6
	ADD R13,R6

	# var t4

	# t4 = 0
	LOD R14,0

	# var t5

	# t5 = 6 * 1
	LOD R15,6
	LOD R6,1
	MUL R15,R6

	# t4 = t4 + t5
	STO (R2+3024),R14
	STO (R2+3028),R15
	ADD R14,R15

	# var t7

	# t7 = t4 * 4
	STO (R2+3024),R14
	MUL R14,R12

	# var t6

	# t6 = arr1 + t7
	LOD R6,(R2+20)
	STO (R2+3032),R14
	ADD R6,R14

	# var t8

	# t8 = * t6
	LOD R7,(R2+3040)
	STO (R2+3036),R6
	LOD R7,(R6+0)

	# var t9

	# t9 = t8 + 6
	STO (R2+3040),R7
	LOD R6,6
	ADD R7,R6

	# * t14 = t9
	STO (R2+3020),R13
	STO (R2+3044),R7
	STO (R13+0),R7

	# var t16

	# t16 = 0
	LOD R5,0

	# var t17

	# t17 = 5 * 1
	LOD R6,5
	LOD R7,1
	MUL R6,R7

	# t16 = t16 + t17
	STO (R2+3048),R5
	STO (R2+3052),R6
	ADD R5,R6

	# var t18

	# t18 = 1 * 9
	LOD R8,9
	MUL R7,R8

	# t16 = t16 + t18
	STO (R2+3048),R5
	STO (R2+3056),R7
	ADD R5,R7

	# var t19

	# t19 = 0 * 81
	LOD R9,0
	LOD R10,81
	MUL R9,R10

	# t16 = t16 + t19
	STO (R2+3048),R5
	STO (R2+3060),R9
	ADD R5,R9

	# var t21

	# t21 = t16 * 4
	STO (R2+3048),R5
	LOD R11,4
	MUL R5,R11

	# var t20

	# t20 = arr3 + t21
	LOD R12,(R2+64)
	STO (R2+3064),R5
	ADD R12,R5

	# var t22

	# t22 = * t20
	LOD R13,(R2+3072)
	STO (R2+3068),R12
	LOD R13,(R12+0)

	# j = t22
	STO (R2+3072),R13

	# output j
	STO (R2+12),R13
	LOD R15,R13
	OTI

	# output L1
	LOD R14,L1
	LOD R15,R14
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
