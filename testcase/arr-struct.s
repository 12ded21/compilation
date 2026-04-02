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

	# var cls

	# var t5

	# var t2

	# var t0

	# var t1

	# var t3

	# var t4

	# var t16

	# var t11

	# var t8

	# var t6

	# var t7

	# var t9

	# var t10

	# var t12

	# var t13

	# var t14

	# var t15

	# var t32

	# var t27

	# var t22

	# var t19

	# var t17

	# var t18

	# var t20

	# var t21

	# var t23

	# var t24

	# var t25

	# var t26

	# var t28

	# var t29

	# var t30

	# var t31

	# var t33

	# var t34

	# var t35

	# var t51

	# var t46

	# var t41

	# var t38

	# var t36

	# var t37

	# var t39

	# var t40

	# var t42

	# var t43

	# var t44

	# var t45

	# var t47

	# var t48

	# var t49

	# var t50

	# var t52

	# var t53

	# var t54

	# var t60

	# var t57

	# var t55

	# var t56

	# var t58

	# var t59

	# var t61

	# var t72

	# var t67

	# var t64

	# var t62

	# var t63

	# var t65

	# var t66

	# var t68

	# var t69

	# var t70

	# var t71

	# var t73

	# var t89

	# var t84

	# var t79

	# var t76

	# var t74

	# var t75

	# var t77

	# var t78

	# var t80

	# var t81

	# var t82

	# var t83

	# var t85

	# var t86

	# var t87

	# var t88

	# var t90

	# var t91

	# var t92

	# var t93

	# var t109

	# var t104

	# var t99

	# var t96

	# var t94

	# var t95

	# var t97

	# var t98

	# var t100

	# var t101

	# var t102

	# var t103

	# var t105

	# var t106

	# var t107

	# var t108

	# var t110

	# var t111

	# var t112

	# var t113

	# t2 = & cls
	LOD R5,(R2+55562)
	LOD R5,R2
	LOD R4,18
	ADD R5,R4

	# t0 = 0
	LOD R6,0

	# nop

	# t0 = t0 + 5
	STO (R2+55566),R6
	LOD R7,5
	ADD R6,R7

	# t3 = t0 * 5554
	STO (R2+55566),R6
	LOD R8,5554
	MUL R6,R8

	# t4 = t2 + t3
	STO (R2+55562),R5
	STO (R2+55574),R6
	ADD R5,R6

	# t5 = t4 + 0
	STO (R2+55578),R5
	LOD R9,0
	ADD R5,R9

	# * t5 = 1
	STO (R2+55558),R5
	LOD R10,1
	STO (R5+0),R10

	# t8 = & cls
	LOD R5,(R2+55590)
	LOD R5,R2
	LOD R4,18
	ADD R5,R4

	# t6 = 0
	LOD R6,0

	# nop

	# t6 = t6 + 5
	STO (R2+55594),R6
	LOD R7,5
	ADD R6,R7

	# t9 = t6 * 5554
	STO (R2+55594),R6
	LOD R8,5554
	MUL R6,R8

	# t10 = t8 + t9
	STO (R2+55590),R5
	STO (R2+55602),R6
	ADD R5,R6

	# t11 = t10 + 14
	STO (R2+55606),R5
	LOD R9,14
	ADD R5,R9

	# nop

	# nop

	# nop

	# nop

	# t15 = t11 + 1108
	STO (R2+55586),R5
	LOD R10,1108
	ADD R5,R10

	# t16 = t15 + 0
	STO (R2+55622),R5
	LOD R11,0
	ADD R5,R11

	# * t16 = 2
	STO (R2+55582),R5
	LOD R12,2
	STO (R5+0),R12

	# t19 = & cls
	LOD R5,(R2+55638)
	LOD R5,R2
	LOD R4,18
	ADD R5,R4

	# t17 = 0
	LOD R6,0

	# nop

	# t17 = t17 + 5
	STO (R2+55642),R6
	LOD R7,5
	ADD R6,R7

	# t20 = t17 * 5554
	STO (R2+55642),R6
	LOD R8,5554
	MUL R6,R8

	# t21 = t19 + t20
	STO (R2+55638),R5
	STO (R2+55650),R6
	ADD R5,R6

	# t22 = t21 + 14
	STO (R2+55654),R5
	LOD R9,14
	ADD R5,R9

	# nop

	# nop

	# nop

	# nop

	# t26 = t22 + 1108
	STO (R2+55634),R5
	LOD R10,1108
	ADD R5,R10

	# t27 = t26 + 14
	STO (R2+55670),R5
	ADD R5,R9

	# nop

	# nop

	# nop

	# nop

	# t31 = t27 + 162
	STO (R2+55630),R5
	LOD R11,162
	ADD R5,R11

	# t32 = t31 + 4
	STO (R2+55686),R5
	LOD R12,4
	ADD R5,R12

	# nop

	# nop

	# nop

	# t35 = t32 + 1
	STO (R2+55626),R5
	LOD R13,1
	ADD R5,R13

	# * t35 = b
	STO (R2+55698),R5
	LOD R14,98
	STC (R5+0),R14

	# t38 = & cls
	LOD R5,(R2+55714)
	LOD R5,R2
	LOD R4,18
	ADD R5,R4

	# t36 = 0
	LOD R6,0

	# nop

	# t36 = t36 + 5
	STO (R2+55718),R6
	LOD R7,5
	ADD R6,R7

	# t39 = t36 * 5554
	STO (R2+55718),R6
	LOD R8,5554
	MUL R6,R8

	# t40 = t38 + t39
	STO (R2+55714),R5
	STO (R2+55726),R6
	ADD R5,R6

	# t41 = t40 + 14
	STO (R2+55730),R5
	LOD R9,14
	ADD R5,R9

	# nop

	# nop

	# nop

	# nop

	# t45 = t41 + 1108
	STO (R2+55710),R5
	LOD R10,1108
	ADD R5,R10

	# t46 = t45 + 14
	STO (R2+55746),R5
	ADD R5,R9

	# nop

	# nop

	# nop

	# nop

	# t50 = t46 + 162
	STO (R2+55706),R5
	LOD R11,162
	ADD R5,R11

	# t51 = t50 + 4
	STO (R2+55762),R5
	LOD R12,4
	ADD R5,R12

	# nop

	# nop

	# nop

	# t54 = t51 + 0
	STO (R2+55702),R5
	LOD R13,0
	ADD R5,R13

	# * t54 = a
	STO (R2+55774),R5
	LOD R14,97
	STC (R5+0),R14

	# goto L2
	JMP L2

	# output L1
	LOD R5,L1
	LOD R15,R5
	OTS

	# label L2
L2:

	# t57 = & cls
	LOD R5,(R2+55782)
	LOD R5,R2
	LOD R4,18
	ADD R5,R4

	# t55 = 0
	LOD R6,0

	# nop

	# t55 = t55 + 5
	STO (R2+55786),R6
	LOD R7,5
	ADD R6,R7

	# t58 = t55 * 5554
	STO (R2+55786),R6
	LOD R8,5554
	MUL R6,R8

	# t59 = t57 + t58
	STO (R2+55782),R5
	STO (R2+55794),R6
	ADD R5,R6

	# t60 = t59 + 0
	STO (R2+55798),R5
	LOD R9,0
	ADD R5,R9

	# t61 = * t60
	LOD R10,(R2+55802)
	STO (R2+55778),R5
	LOD R10,(R5+0)

	# i = t61
	STO (R2+55802),R10

	# t64 = & cls
	LOD R11,(R2+55814)
	LOD R11,R2
	LOD R4,18
	ADD R11,R4

	# t62 = 0

	# nop

	# t62 = t62 + 5
	STO (R2+55818),R9
	ADD R9,R7

	# t65 = t62 * 5554
	STO (R2+55818),R9
	MUL R9,R8

	# t66 = t64 + t65
	STO (R2+55814),R11
	STO (R2+55826),R9
	ADD R11,R9

	# t67 = t66 + 14
	STO (R2+55830),R11
	LOD R12,14
	ADD R11,R12

	# nop

	# nop

	# nop

	# nop

	# t71 = t67 + 1108
	STO (R2+55810),R11
	LOD R13,1108
	ADD R11,R13

	# t72 = t71 + 0
	STO (R2+55846),R11
	LOD R14,0
	ADD R11,R14

	# t73 = * t72
	LOD R15,(R2+55850)
	STO (R2+55806),R11
	LOD R15,(R11+0)

	# j = t73
	STO (R2+55850),R15

	# t76 = & cls
	LOD R5,(R2+55866)
	LOD R5,R2
	LOD R4,18
	ADD R5,R4

	# t74 = 0

	# nop

	# t74 = t74 + 5
	STO (R2+55870),R14
	ADD R14,R7

	# t77 = t74 * 5554
	STO (R2+55870),R14
	MUL R14,R8

	# t78 = t76 + t77
	STO (R2+55866),R5
	STO (R2+55878),R14
	ADD R5,R14

	# t79 = t78 + 14
	STO (R2+55882),R5
	ADD R5,R12

	# nop

	# nop

	# nop

	# nop

	# t83 = t79 + 1108
	STO (R2+55862),R5
	ADD R5,R13

	# t84 = t83 + 14
	STO (R2+55898),R5
	ADD R5,R12

	# nop

	# nop

	# nop

	# nop

	# t88 = t84 + 162
	STO (R2+55858),R5
	LOD R5,162
	LOD R6,(R2+55858)
	LOD R4,STATIC
	STO (R4+0),R5
	ADD R6,R5

	# t89 = t88 + 4
	STO (R2+55914),R6
	LOD R5,4
	ADD R6,R5

	# nop

	# nop

	# nop

	# t92 = t89 + 0
	STO (R2+55854),R6
	LOD R6,0
	LOD R7,(R2+55854)
	LOD R4,STATIC
	STO (R4+0),R6
	ADD R7,R6

	# t93 = * t92
	LDC R6,(R2+55930)
	STO (R2+55926),R7
	LDC R6,(R7+0)

	# a = t93
	STC (R2+55930),R6

	# t96 = & cls
	LOD R7,(R2+55943)
	LOD R7,R2
	LOD R4,18
	ADD R7,R4

	# t94 = 0
	LOD R8,0

	# nop

	# t94 = t94 + 5
	STO (R2+55947),R8
	LOD R8,5
	LOD R9,(R2+55947)
	LOD R4,STATIC
	STO (R4+0),R8
	ADD R9,R8

	# t97 = t94 * 5554
	STO (R2+55947),R9
	LOD R8,5554
	MUL R9,R8

	# t98 = t96 + t97
	STO (R2+55943),R7
	STO (R2+55955),R9
	ADD R7,R9

	# t99 = t98 + 14
	STO (R2+55959),R7
	ADD R7,R12

	# nop

	# nop

	# nop

	# nop

	# t103 = t99 + 1108
	STO (R2+55939),R7
	ADD R7,R13

	# t104 = t103 + 14
	STO (R2+55975),R7
	ADD R7,R12

	# nop

	# nop

	# nop

	# nop

	# t108 = t104 + 162
	STO (R2+55935),R7
	LOD R7,162
	LOD R9,(R2+55935)
	LOD R4,STATIC
	STO (R4+0),R7
	ADD R9,R7

	# t109 = t108 + 4
	STO (R2+55991),R9
	LOD R4,STATIC
	STO (R4+0),R5
	ADD R9,R5

	# nop

	# nop

	# nop

	# t112 = t109 + 1
	STO (R2+55931),R9
	LOD R5,1
	ADD R9,R5

	# t113 = * t112
	LDC R7,(R2+56007)
	STO (R2+56003),R9
	LDC R7,(R9+0)

	# b = t113
	STC (R2+56007),R7

	# goto L3
	LOD R4,STATIC
	STO (R4+0),R5
	STC (R2+16),R6
	STC (R2+17),R7
	LOD R4,STATIC
	STO (R4+0),R8
	STO (R2+8),R10
	STO (R2+12),R15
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
