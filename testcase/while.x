
# tac list

0x61d0f81d64f0	label main
0x61d0f81d6540	begin int
0x61d0f81d5850	var i
0x61d0f81d5940	var j
0x61d0f81d5ca0	var t0
0x61d0f81d5ff0	var t1
0x61d0f81d5aa0	i = 0
0x61d0f81d5b10	input j
0x61d0f81d61a0	label L1
0x61d0f81d5cf0	t0 = (i < j)
0x61d0f81d6350	ifz t0 goto L2
0x61d0f81d5da0	output i
0x61d0f81d6040	nop
0x61d0f81d6090	i = i + 1
0x61d0f81d61f0	goto L1
0x61d0f81d6300	label L2
0x61d0f81d6420	output L3
0x61d0f81d6590	end
