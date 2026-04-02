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

	# var a

	# var b

	# var c1

	# var t0

	# var t1

	# var t8

	# var t2

	# var t3

	# var t4

	# var t5

	# var t6

	# var t7

	# var t20

	# var t15

	# var t9

	# var t10

	# var t11

	# var t12

	# var t13

	# var t14

	# var t16

	# var t17

	# var t18

	# var t19

	# var t21

	# var t22

	# var t23

	# var t35

	# var t30

	# var t24

	# var t25

	# var t26

	# var t27

	# var t28

	# var t29

	# var t31

	# var t32

	# var t33

	# var t34

	# var t36

	# var t37

	# var t38

	# var t39

	# var t40

	# var t41

	# var t48

	# var t42

	# var t43

	# var t44

	# var t45

	# var t46

	# var t47

	# var t49

	# var t61

	# var t56

	# var t50

	# var t51

	# var t52

	# var t53

	# var t54

	# var t55

	# var t57

	# var t58

	# var t59

	# var t60

	# var t62

	# var t63

	# var t64

	# var t65

	# var t77

	# var t72

	# var t66

	# var t67

	# var t68

	# var t69

	# var t70

	# var t71

	# var t73

	# var t74

	# var t75

	# var t76

	# var t78

	# var t79

	# var t80

	# var t81

	# t1 = & c1
	LOD R5,(R2+5576)
	LOD R5,R2
	LOD R4,18
	ADD R5,R4

	# t0 = t1 + 0
	STO (R2+5576),R5
	LOD R6,0
	ADD R5,R6

	# * t0 = 1
	STO (R2+5572),R5
	LOD R7,1
	STO (R5+0),R7

	# t3 = & c1
	LOD R5,(R2+5588)
	LOD R5,R2
	LOD R4,18
	ADD R5,R4

	# t2 = t3 + 14
	STO (R2+5588),R5
	LOD R6,14
	ADD R5,R6

	# nop

	# nop

	# nop

	# nop

	# t7 = t2 + 1108
	STO (R2+5584),R5
	LOD R7,1108
	ADD R5,R7

	# t8 = t7 + 0
	STO (R2+5604),R5
	LOD R8,0
	ADD R5,R8

	# * t8 = 2
	STO (R2+5580),R5
	LOD R9,2
	STO (R5+0),R9

	# t10 = & c1
	LOD R5,(R2+5620)
	LOD R5,R2
	LOD R4,18
	ADD R5,R4

	# t9 = t10 + 14
	STO (R2+5620),R5
	LOD R6,14
	ADD R5,R6

	# nop

	# nop

	# nop

	# nop

	# t14 = t9 + 1108
	STO (R2+5616),R5
	LOD R7,1108
	ADD R5,R7

	# t15 = t14 + 14
	STO (R2+5636),R5
	ADD R5,R6

	# nop

	# nop

	# nop

	# nop

	# t19 = t15 + 162
	STO (R2+5612),R5
	LOD R8,162
	ADD R5,R8

	# t20 = t19 + 4
	STO (R2+5652),R5
	LOD R9,4
	ADD R5,R9

	# nop

	# nop

	# nop

	# t23 = t20 + 1
	STO (R2+5608),R5
	LOD R10,1
	ADD R5,R10

	# * t23 = b
	STO (R2+5664),R5
	LOD R11,98
	STC (R5+0),R11

	# t25 = & c1
	LOD R5,(R2+5680)
	LOD R5,R2
	LOD R4,18
	ADD R5,R4

	# t24 = t25 + 14
	STO (R2+5680),R5
	LOD R6,14
	ADD R5,R6

	# nop

	# nop

	# nop

	# nop

	# t29 = t24 + 1108
	STO (R2+5676),R5
	LOD R7,1108
	ADD R5,R7

	# t30 = t29 + 14
	STO (R2+5696),R5
	ADD R5,R6

	# nop

	# nop

	# nop

	# nop

	# t34 = t30 + 162
	STO (R2+5672),R5
	LOD R8,162
	ADD R5,R8

	# t35 = t34 + 4
	STO (R2+5712),R5
	LOD R9,4
	ADD R5,R9

	# nop

	# nop

	# nop

	# t38 = t35 + 0
	STO (R2+5668),R5
	LOD R10,0
	ADD R5,R10

	# * t38 = a
	STO (R2+5724),R5
	LOD R11,97
	STC (R5+0),R11

	# goto L2
	JMP L2

	# output L1
	LOD R5,L1
	LOD R15,R5
	OTS

	# label L2
L2:

	# t40 = & c1
	LOD R5,(R2+5732)
	LOD R5,R2
	LOD R4,18
	ADD R5,R4

	# t39 = t40 + 0
	STO (R2+5732),R5
	LOD R6,0
	ADD R5,R6

	# t41 = * t39
	LOD R7,(R2+5736)
	STO (R2+5728),R5
	LOD R7,(R5+0)

	# i = t41
	STO (R2+5736),R7

	# t43 = & c1
	LOD R8,(R2+5748)
	LOD R8,R2
	LOD R4,18
	ADD R8,R4

	# t42 = t43 + 14
	STO (R2+5748),R8
	LOD R9,14
	ADD R8,R9

	# nop

	# nop

	# nop

	# nop

	# t47 = t42 + 1108
	STO (R2+5744),R8
	LOD R10,1108
	ADD R8,R10

	# t48 = t47 + 0
	STO (R2+5764),R8
	ADD R8,R6

	# t49 = * t48
	LOD R11,(R2+5768)
	STO (R2+5740),R8
	LOD R11,(R8+0)

	# j = t49
	STO (R2+5768),R11

	# t51 = & c1
	LOD R12,(R2+5784)
	LOD R12,R2
	LOD R4,18
	ADD R12,R4

	# t50 = t51 + 14
	STO (R2+5784),R12
	ADD R12,R9

	# nop

	# nop

	# nop

	# nop

	# t55 = t50 + 1108
	STO (R2+5780),R12
	ADD R12,R10

	# t56 = t55 + 14
	STO (R2+5800),R12
	ADD R12,R9

	# nop

	# nop

	# nop

	# nop

	# t60 = t56 + 162
	STO (R2+5776),R12
	LOD R13,162
	ADD R12,R13

	# t61 = t60 + 4
	STO (R2+5816),R12
	LOD R14,4
	ADD R12,R14

	# nop

	# nop

	# nop

	# t64 = t61 + 0
	STO (R2+5772),R12
	ADD R12,R6

	# t65 = * t64
	LDC R15,(R2+5832)
	STO (R2+5828),R12
	LDC R15,(R12+0)

	# a = t65
	STC (R2+5832),R15

	# t67 = & c1
	LOD R5,(R2+5845)
	LOD R5,R2
	LOD R4,18
	ADD R5,R4

	# t66 = t67 + 14
	STO (R2+5845),R5
	ADD R5,R9

	# nop

	# nop

	# nop

	# nop

	# t71 = t66 + 1108
	STO (R2+5841),R5
	ADD R5,R10

	# t72 = t71 + 14
	STO (R2+5861),R5
	ADD R5,R9

	# nop

	# nop

	# nop

	# nop

	# t76 = t72 + 162
	STO (R2+5837),R5
	ADD R5,R13

	# t77 = t76 + 4
	STO (R2+5877),R5
	ADD R5,R14

	# nop

	# nop

	# nop

	# t80 = t77 + 1
	STO (R2+5833),R5
	LOD R5,1
	LOD R6,(R2+5833)
	LOD R4,STATIC
	STO (R4+0),R5
	ADD R6,R5

	# t81 = * t80
	LDC R5,(R2+5893)
	STO (R2+5889),R6
	LDC R5,(R6+0)

	# b = t81
	STC (R2+5893),R5

	# goto L3
	STC (R2+17),R5
	STO (R2+8),R7
	STO (R2+12),R11
	STC (R2+16),R15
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

	# output a
	LDC R7,(R2+16)
	LOD R15,R7
	OTC

	# output b
	LDC R8,(R2+17)
	LOD R15,R8
	OTC

	# output L1
	LOD R9,L1
	LOD R15,R9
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
