	# head
	LOD R2,STACK
	STO (R2),0
	LOD R4,EXIT
	STO (R2+4),R4

	# label main
main:

	# begin int

	# var i

	# var temp

	# var temp2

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

	# var t21

	# var t22

	# var t23

	# var t24

	# var t25

	# var t26

	# var t27

	# var t28

	# var t29

	# var t30

	# var t31

	# var t32

	# var t33

	# var t34

	# var t35

	# var t36

	# var t37

	# var t38

	# var t39

	# var t40

	# var t41

	# var t42

	# var t43

	# var t44

	# var t45

	# var t46

	# var t47

	# var t48

	# var t49

	# var t50

	# var t51

	# var t52

	# var t53

	# var t54

	# var t55

	# var t56

	# var t57

	# var t58

	# var t59

	# var t60

	# var t61

	# var t62

	# var t63

	# var t64

	# var t65

	# var t66

	# var t67

	# var t68

	# var t69

	# var t70

	# var t71

	# var t72

	# var t73

	# var t74

	# var t75

	# var t76

	# var t77

	# var t78

	# var t79

	# var t80

	# var t81

	# var t82

	# var t83

	# var t84

	# var t85

	# var t86

	# var t87

	# var t88

	# var t89

	# var t90

	# var t91

	# temp = 56422
	LOD R5,56422

	# i = 0
	LOD R6,0

	# label L1
	STO (R2+12),R5
	STO (R2+8),R6
L1:

	# t0 = (i < 12)
	LOD R5,(R2+8)
	LOD R6,12
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JLZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t0 goto L2
	STO (R2+20),R5
	TST R5
	JEZ L2

	# temp2 = 0
	LOD R7,0

	# t1 = (temp == 7340)
	LOD R8,(R2+12)
	LOD R9,7340
	SUB R8,R9
	TST R8
	LOD R3,R1+40
	JEZ R3
	LOD R8,0
	LOD R3,R1+24
	JMP R3
	LOD R8,1

	# ifz t1 goto L4
	STO (R2+16),R7
	STO (R2+24),R8
	TST R8
	JEZ L4

	# t2 = 50636 * i
	LOD R10,50636
	LOD R11,(R2+8)
	MUL R10,R11

	# t3 = temp - t2
	LOD R12,(R2+12)
	STO (R2+28),R10
	SUB R12,R10

	# temp2 = t3
	STO (R2+32),R12

	# output L3
	LOD R7,L3
	LOD R15,R7
	OTS

	# label L4
	STO (R2+16),R12
L4:

	# t4 = (temp == 28935)
	LOD R5,(R2+12)
	LOD R6,28935
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t4 goto L6
	STO (R2+36),R5
	TST R5
	JEZ L6

	# t5 = 2027 * i
	LOD R7,2027
	LOD R8,(R2+8)
	MUL R7,R8

	# t6 = temp - t5
	LOD R9,(R2+12)
	STO (R2+40),R7
	SUB R9,R7

	# temp2 = t6
	STO (R2+44),R9

	# output L5
	LOD R10,L5
	LOD R15,R10
	OTS

	# label L6
	STO (R2+16),R9
L6:

	# t7 = (temp == 26028)
	LOD R5,(R2+12)
	LOD R6,26028
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t7 goto L8
	STO (R2+48),R5
	TST R5
	JEZ L8

	# t8 = temp / 70
	LOD R7,(R2+12)
	LOD R8,70
	DIV R7,R8

	# t9 = t8 + 39976
	STO (R2+52),R7
	LOD R9,39976
	ADD R7,R9

	# temp2 = t9
	STO (R2+56),R7

	# output L7
	LOD R10,L7
	LOD R15,R10
	OTS

	# label L8
	STO (R2+16),R7
L8:

	# t10 = (temp == 56422)
	LOD R5,(R2+12)
	LOD R6,56422
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t10 goto L10
	STO (R2+60),R5
	TST R5
	JEZ L10

	# t11 = temp / 39
	LOD R7,(R2+12)
	LOD R8,39
	DIV R7,R8

	# t12 = t11 + 6265
	STO (R2+64),R7
	LOD R9,6265
	ADD R7,R9

	# temp2 = t12
	STO (R2+68),R7

	# output L9
	LOD R10,L9
	LOD R15,R10
	OTS

	# label L10
	STO (R2+16),R7
L10:

	# t13 = (temp == 12188)
	LOD R5,(R2+12)
	LOD R6,12188
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t13 goto L12
	STO (R2+72),R5
	TST R5
	JEZ L12

	# t14 = 13773 * i
	LOD R7,13773
	LOD R8,(R2+8)
	MUL R7,R8

	# t15 = 27266 - t14
	LOD R9,27266
	STO (R2+76),R7
	SUB R9,R7

	# temp2 = t15
	STO (R2+80),R9

	# output L11
	LOD R10,L11
	LOD R15,R10
	OTS

	# label L12
	STO (R2+16),R9
L12:

	# t16 = (temp == 10943)
	LOD R5,(R2+12)
	LOD R6,10943
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t16 goto L14
	STO (R2+84),R5
	TST R5
	JEZ L14

	# t17 = 24538 * i
	LOD R7,24538
	LOD R8,(R2+8)
	MUL R7,R8

	# t18 = temp + t17
	LOD R9,(R2+12)
	STO (R2+88),R7
	ADD R9,R7

	# temp2 = t18
	STO (R2+92),R9

	# output L13
	LOD R10,L13
	LOD R15,R10
	OTS

	# label L14
	STO (R2+16),R9
L14:

	# t19 = (temp == 21140)
	LOD R5,(R2+12)
	LOD R6,21140
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t19 goto L16
	STO (R2+96),R5
	TST R5
	JEZ L16

	# t20 = temp / 18
	LOD R7,(R2+12)
	LOD R8,18
	DIV R7,R8

	# t21 = t20 + 3561
	STO (R2+100),R7
	LOD R9,3561
	ADD R7,R9

	# temp2 = t21
	STO (R2+104),R7

	# output L15
	LOD R10,L15
	LOD R15,R10
	OTS

	# label L16
	STO (R2+16),R7
L16:

	# t22 = (temp == 17810)
	LOD R5,(R2+12)
	LOD R6,17810
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t22 goto L18
	STO (R2+108),R5
	TST R5
	JEZ L18

	# t23 = 62623 * i
	LOD R7,62623
	LOD R8,(R2+8)
	MUL R7,R8

	# t24 = 16198 - t23
	LOD R9,16198
	STO (R2+112),R7
	SUB R9,R7

	# temp2 = t24
	STO (R2+116),R9

	# output L17
	LOD R10,L17
	LOD R15,R10
	OTS

	# label L18
	STO (R2+16),R9
L18:

	# t25 = (temp == 7711)
	LOD R5,(R2+12)
	LOD R6,7711
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t25 goto L20
	STO (R2+120),R5
	TST R5
	JEZ L20

	# t26 = 44131 * i
	LOD R7,44131
	LOD R8,(R2+8)
	MUL R7,R8

	# t27 = temp + t26
	LOD R9,(R2+12)
	STO (R2+124),R7
	ADD R9,R7

	# temp2 = t27
	STO (R2+128),R9

	# output L19
	LOD R10,L19
	LOD R15,R10
	OTS

	# label L20
	STO (R2+16),R9
L20:

	# t28 = (temp == 13607)
	LOD R5,(R2+12)
	LOD R6,13607
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t28 goto L22
	STO (R2+132),R5
	TST R5
	JEZ L22

	# t29 = temp / 47
	LOD R7,(R2+12)
	LOD R8,47
	DIV R7,R8

	# t30 = t29 + 9692
	STO (R2+136),R7
	LOD R9,9692
	ADD R7,R9

	# temp2 = t30
	STO (R2+140),R7

	# output L21
	LOD R10,L21
	LOD R15,R10
	OTS

	# label L22
	STO (R2+16),R7
L22:

	# t31 = (temp == 48141)
	LOD R5,(R2+12)
	LOD R6,48141
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t31 goto L24
	STO (R2+144),R5
	TST R5
	JEZ L24

	# t32 = 55016 * i
	LOD R7,55016
	LOD R8,(R2+8)
	MUL R7,R8

	# t33 = temp + t32
	LOD R9,(R2+12)
	STO (R2+148),R7
	ADD R9,R7

	# temp2 = t33
	STO (R2+152),R9

	# output L23
	LOD R10,L23
	LOD R15,R10
	OTS

	# label L24
	STO (R2+16),R9
L24:

	# t34 = (temp == 11697)
	LOD R5,(R2+12)
	LOD R6,11697
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t34 goto L26
	STO (R2+156),R5
	TST R5
	JEZ L26

	# t35 = 62840 * i
	LOD R7,62840
	LOD R8,(R2+8)
	MUL R7,R8

	# t36 = temp + t35
	LOD R9,(R2+12)
	STO (R2+160),R7
	ADD R9,R7

	# temp2 = t36
	STO (R2+164),R9

	# output L25
	LOD R10,L25
	LOD R15,R10
	OTS

	# label L26
	STO (R2+16),R9
L26:

	# t37 = (temp == 35028)
	LOD R5,(R2+12)
	LOD R6,35028
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t37 goto L28
	STO (R2+168),R5
	TST R5
	JEZ L28

	# t38 = temp / 178
	LOD R7,(R2+12)
	LOD R8,178
	DIV R7,R8

	# t39 = t38 + 18141
	STO (R2+172),R7
	LOD R9,18141
	ADD R7,R9

	# temp2 = t39
	STO (R2+176),R7

	# output L27
	LOD R10,L27
	LOD R15,R10
	OTS

	# label L28
	STO (R2+16),R7
L28:

	# t40 = (temp == 24485)
	LOD R5,(R2+12)
	LOD R6,24485
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t40 goto L30
	STO (R2+180),R5
	TST R5
	JEZ L30

	# t41 = 48033 * i
	LOD R7,48033
	LOD R8,(R2+8)
	MUL R7,R8

	# t42 = temp - t41
	LOD R9,(R2+12)
	STO (R2+184),R7
	SUB R9,R7

	# temp2 = t42
	STO (R2+188),R9

	# output L29
	LOD R10,L29
	LOD R15,R10
	OTS

	# label L30
	STO (R2+16),R9
L30:

	# t43 = (temp == 9981)
	LOD R5,(R2+12)
	LOD R6,9981
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t43 goto L31
	STO (R2+192),R5
	TST R5
	JEZ L31

	# t44 = 161 * i
	LOD R7,161
	LOD R8,(R2+8)
	MUL R7,R8

	# t45 = temp - t44
	LOD R9,(R2+12)
	STO (R2+196),R7
	SUB R9,R7

	# temp2 = t45
	STO (R2+200),R9

	# output L23
	LOD R10,L23
	LOD R15,R10
	OTS

	# label L31
	STO (R2+16),R9
L31:

	# t46 = (temp == 39373)
	LOD R5,(R2+12)
	LOD R6,39373
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t46 goto L33
	STO (R2+204),R5
	TST R5
	JEZ L33

	# t47 = 6776 * i
	LOD R7,6776
	LOD R8,(R2+8)
	MUL R7,R8

	# t48 = temp - t47
	LOD R9,(R2+12)
	STO (R2+208),R7
	SUB R9,R7

	# temp2 = t48
	STO (R2+212),R9

	# output L32
	LOD R10,L32
	LOD R15,R10
	OTS

	# label L33
	STO (R2+16),R9
L33:

	# t49 = (temp == 57509)
	LOD R5,(R2+12)
	LOD R6,57509
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t49 goto L35
	STO (R2+216),R5
	TST R5
	JEZ L35

	# t50 = 17159 * i
	LOD R7,17159
	LOD R8,(R2+8)
	MUL R7,R8

	# t51 = temp - t50
	LOD R9,(R2+12)
	STO (R2+220),R7
	SUB R9,R7

	# temp2 = t51
	STO (R2+224),R9

	# output L34
	LOD R10,L34
	LOD R15,R10
	OTS

	# label L35
	STO (R2+16),R9
L35:

	# t52 = (temp == 51842)
	LOD R5,(R2+12)
	LOD R6,51842
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t52 goto L37
	STO (R2+228),R5
	TST R5
	JEZ L37

	# t53 = temp / 102
	LOD R7,(R2+12)
	LOD R8,102
	DIV R7,R8

	# t54 = t53 + 57001
	STO (R2+232),R7
	LOD R9,57001
	ADD R7,R9

	# temp2 = t54
	STO (R2+236),R7

	# output L36
	LOD R10,L36
	LOD R15,R10
	OTS

	# label L37
	STO (R2+16),R7
L37:

	# t55 = (temp == 40347)
	LOD R5,(R2+12)
	LOD R6,40347
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t55 goto L39
	STO (R2+240),R5
	TST R5
	JEZ L39

	# t56 = 2568 * i
	LOD R7,2568
	LOD R8,(R2+8)
	MUL R7,R8

	# t57 = 54615 - t56
	LOD R9,54615
	STO (R2+244),R7
	SUB R9,R7

	# temp2 = t57
	STO (R2+248),R9

	# output L38
	LOD R10,L38
	LOD R15,R10
	OTS

	# label L39
	STO (R2+16),R9
L39:

	# t58 = (temp == 8854)
	LOD R5,(R2+12)
	LOD R6,8854
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t58 goto L41
	STO (R2+252),R5
	TST R5
	JEZ L41

	# t59 = temp / 50
	LOD R7,(R2+12)
	LOD R8,50
	DIV R7,R8

	# t60 = t59 + 25851
	STO (R2+256),R7
	LOD R9,25851
	ADD R7,R9

	# temp2 = t60
	STO (R2+260),R7

	# output L40
	LOD R10,L40
	LOD R15,R10
	OTS

	# label L41
	STO (R2+16),R7
L41:

	# t61 = (temp == 10116)
	LOD R5,(R2+12)
	LOD R6,10116
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t61 goto L43
	STO (R2+264),R5
	TST R5
	JEZ L43

	# t62 = temp / 53
	LOD R7,(R2+12)
	LOD R8,53
	DIV R7,R8

	# t63 = t62 + 13417
	STO (R2+268),R7
	LOD R9,13417
	ADD R7,R9

	# temp2 = t63
	STO (R2+272),R7

	# output L42
	LOD R10,L42
	LOD R15,R10
	OTS

	# label L43
	STO (R2+16),R7
L43:

	# t64 = (temp == 20947)
	LOD R5,(R2+12)
	LOD R6,20947
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t64 goto L45
	STO (R2+276),R5
	TST R5
	JEZ L45

	# t65 = 43689 * i
	LOD R7,43689
	LOD R8,(R2+8)
	MUL R7,R8

	# t66 = 64044 - t65
	LOD R9,64044
	STO (R2+280),R7
	SUB R9,R7

	# temp2 = t66
	STO (R2+284),R9

	# output L44
	LOD R10,L44
	LOD R15,R10
	OTS

	# label L45
	STO (R2+16),R9
L45:

	# t67 = (temp == 21250)
	LOD R5,(R2+12)
	LOD R6,21250
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t67 goto L47
	STO (R2+288),R5
	TST R5
	JEZ L47

	# t68 = 29723 * i
	LOD R7,29723
	LOD R8,(R2+8)
	MUL R7,R8

	# t69 = temp - t68
	LOD R9,(R2+12)
	STO (R2+292),R7
	SUB R9,R7

	# temp2 = t69
	STO (R2+296),R9

	# output L46
	LOD R10,L46
	LOD R15,R10
	OTS

	# label L47
	STO (R2+16),R9
L47:

	# t70 = (temp == 16416)
	LOD R5,(R2+12)
	LOD R6,16416
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t70 goto L49
	STO (R2+300),R5
	TST R5
	JEZ L49

	# t71 = 41523 * i
	LOD R7,41523
	LOD R8,(R2+8)
	MUL R7,R8

	# t72 = temp - t71
	LOD R9,(R2+12)
	STO (R2+304),R7
	SUB R9,R7

	# temp2 = t72
	STO (R2+308),R9

	# output L48
	LOD R10,L48
	LOD R15,R10
	OTS

	# label L49
	STO (R2+16),R9
L49:

	# t73 = (temp == 13204)
	LOD R5,(R2+12)
	LOD R6,13204
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t73 goto L51
	STO (R2+312),R5
	TST R5
	JEZ L51

	# t74 = temp / 193
	LOD R7,(R2+12)
	LOD R8,193
	DIV R7,R8

	# t75 = t74 + 53788
	STO (R2+316),R7
	LOD R9,53788
	ADD R7,R9

	# temp2 = t75
	STO (R2+320),R7

	# output L50
	LOD R10,L50
	LOD R15,R10
	OTS

	# label L51
	STO (R2+16),R7
L51:

	# t76 = (temp == 47597)
	LOD R5,(R2+12)
	LOD R6,47597
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t76 goto L53
	STO (R2+324),R5
	TST R5
	JEZ L53

	# t77 = 59581 * i
	LOD R7,59581
	LOD R8,(R2+8)
	MUL R7,R8

	# t78 = temp + t77
	LOD R9,(R2+12)
	STO (R2+328),R7
	ADD R9,R7

	# temp2 = t78
	STO (R2+332),R9

	# output L52
	LOD R10,L52
	LOD R15,R10
	OTS

	# label L53
	STO (R2+16),R9
L53:

	# t79 = (temp == 45195)
	LOD R5,(R2+12)
	LOD R6,45195
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t79 goto L55
	STO (R2+336),R5
	TST R5
	JEZ L55

	# t80 = 22361 * i
	LOD R7,22361
	LOD R8,(R2+8)
	MUL R7,R8

	# t81 = temp - t80
	LOD R9,(R2+12)
	STO (R2+340),R7
	SUB R9,R7

	# temp2 = t81
	STO (R2+344),R9

	# output L54
	LOD R10,L54
	LOD R15,R10
	OTS

	# label L55
	STO (R2+16),R9
L55:

	# t82 = (temp == 6032)
	LOD R5,(R2+12)
	LOD R6,6032
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t82 goto L56
	STO (R2+348),R5
	TST R5
	JEZ L56

	# t83 = 1021 * i
	LOD R7,1021
	LOD R8,(R2+8)
	MUL R7,R8

	# t84 = temp + t83
	LOD R9,(R2+12)
	STO (R2+352),R7
	ADD R9,R7

	# temp2 = t84
	STO (R2+356),R9

	# output L23
	LOD R10,L23
	LOD R15,R10
	OTS

	# label L56
	STO (R2+16),R9
L56:

	# t85 = (temp == 17276)
	LOD R5,(R2+12)
	LOD R6,17276
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t85 goto L58
	STO (R2+360),R5
	TST R5
	JEZ L58

	# t86 = 21834 * i
	LOD R7,21834
	LOD R8,(R2+8)
	MUL R7,R8

	# t87 = 18047 - t86
	LOD R9,18047
	STO (R2+364),R7
	SUB R9,R7

	# temp2 = t87
	STO (R2+368),R9

	# output L57
	LOD R10,L57
	LOD R15,R10
	OTS

	# label L58
	STO (R2+16),R9
L58:

	# t88 = (temp == 34923)
	LOD R5,(R2+12)
	LOD R6,34923
	SUB R5,R6
	TST R5
	LOD R3,R1+40
	JEZ R3
	LOD R5,0
	LOD R3,R1+24
	JMP R3
	LOD R5,1

	# ifz t88 goto L60
	STO (R2+372),R5
	TST R5
	JEZ L60

	# t89 = 32482 * i
	LOD R7,32482
	LOD R8,(R2+8)
	MUL R7,R8

	# t90 = temp - t89
	LOD R9,(R2+12)
	STO (R2+376),R7
	SUB R9,R7

	# temp2 = t90
	STO (R2+380),R9

	# output L59
	LOD R10,L59
	LOD R15,R10
	OTS

	# label L60
	STO (R2+16),R9
L60:

	# temp = temp2
	LOD R5,(R2+16)

	# nop

	# i = i + 1
	LOD R6,(R2+8)
	LOD R7,1
	ADD R6,R7

	# goto L1
	STO (R2+12),R5
	STO (R2+8),R6
	JMP L1

	# label L2
L2:

	# output L61
	LOD R5,L61
	LOD R15,R5
	OTS

	# end
	LOD R3,(R2+4)
	LOD R2,(R2)
	JMP R3

	# tail
EXIT:
	END
L61:
	DBS 10,0
L59:
	DBS 103,0
L57:
	DBS 118,0
L54:
	DBS 106,0
L52:
	DBS 119,0
L50:
	DBS 112,0
L48:
	DBS 108,0
L46:
	DBS 116,0
L44:
	DBS 114,0
L42:
	DBS 105,0
L40:
	DBS 102,0
L38:
	DBS 110,0
L36:
	DBS 122,0
L34:
	DBS 101,0
L32:
	DBS 121,0
L29:
	DBS 99,0
L27:
	DBS 111,0
L25:
	DBS 120,0
L23:
	DBS 32,0
L21:
	DBS 115,0
L19:
	DBS 97,0
L17:
	DBS 113,0
L15:
	DBS 98,0
L13:
	DBS 100,0
L11:
	DBS 104,0
L9:
	DBS 109,0
L7:
	DBS 117,0
L5:
	DBS 33,0
L3:
	DBS 107,0
STATIC:
	DBN 0,0
STACK:
