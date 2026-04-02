
# tac list

0x5db176ecc7b0	var i
0x5db176ecd600	label main
0x5db176ecd650	begin int
0x5db176ecc940	var a
0x5db176ecca30	var b
0x5db176eccb20	var c
0x5db176eccdd0	var t0
0x5db176ecd310	var t1
0x5db176eccb90	input a
0x5db176eccc00	input b
0x5db176ecce20	actual b
0x5db176ecce70	actual a
0x5db176eccee0	t0 = call max
0x5db176eccf60	c = t0
0x5db176eccfd0	output c
0x5db176ecd0c0	output L1
0x5db176ecd360	nop
0x5db176ecd3b0	i = i + 1
0x5db176ecd420	output i
0x5db176ecd510	output L2
0x5db176ecd6a0	end
0x5db176ece0d0	label max
0x5db176ece120	begin char
0x5db176ecd7b0	formal x
0x5db176ecd8a0	formal y
0x5db176ecda30	var t2
0x5db176ecda80	t2 = (x > y)
0x5db176ecde70	ifz t2 goto L3
0x5db176ecdb40	i = x
0x5db176ecdec0	goto L4
0x5db176ecdd10	label L3
0x5db176ecdc00	i = y
0x5db176ecde20	label L4
0x5db176ecdf60	return i
0x5db176ece170	end
