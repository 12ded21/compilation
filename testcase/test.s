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

	# a = 1
	LOD R5,1

	# nop

	# b = 1
	LOD R6,1

	# goto L2
	STO (R2+8),R5
	STO (R2+12),R6
	JMP L2

	# label L1
L1:

	# b = 2
	LOD R5,2

	# label L2
	STO (R2+12),R5
L2:

	# output b
	LOD R5,(R2+12)
	LOD R15,R5
	OTI

	# end
	LOD R3,(R2+4)
	LOD R2,(R2)
	JMP R3

	# tail
EXIT:
	END
STATIC:
	DBN 0,0
STACK:
