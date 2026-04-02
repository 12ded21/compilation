
# tac list

0x5d5dbb719ac0	label main
0x5d5dbb719b10	begin int
0x5d5dbb717850	var i
0x5d5dbb717940	var j
0x5d5dbb717ca0	var t0
0x5d5dbb718250	var t2
0x5d5dbb717f40	var t1
0x5d5dbb718d40	var t3
0x5d5dbb7191b0	var t5
0x5d5dbb718f40	var t4
0x5d5dbb7179b0	input j
0x5d5dbb717b10	i = 0
0x5d5dbb718780	label L5
0x5d5dbb717cf0	t0 = (i < j)
0x5d5dbb718a40	ifz t0 goto L2
0x5d5dbb7182a0	t2 = (i > 10)
0x5d5dbb718600	ifz t2 goto L4
0x5d5dbb718390	output L3
0x5d5dbb7184a0	goto L2
0x5d5dbb7185b0	label L4
0x5d5dbb718670	output i
0x5d5dbb718890	label L1
0x5d5dbb717f90	nop
0x5d5dbb717fe0	i = i + 1
0x5d5dbb7188e0	goto L5
0x5d5dbb7189f0	label L2
0x5d5dbb718b10	output L6
0x5d5dbb718bb0	i = 0
0x5d5dbb7196e0	label L11
0x5d5dbb718d90	t3 = (i < j)
0x5d5dbb7199a0	ifz t3 goto L8
0x5d5dbb719200	t5 = (i == 10)
0x5d5dbb719560	ifz t5 goto L10
0x5d5dbb7192f0	output L9
0x5d5dbb719400	goto L7
0x5d5dbb719510	label L10
0x5d5dbb7195d0	output i
0x5d5dbb7197f0	label L7
0x5d5dbb718f90	nop
0x5d5dbb718fe0	i = i + 1
0x5d5dbb719840	goto L11
0x5d5dbb719950	label L8
0x5d5dbb7199f0	output L6
0x5d5dbb719b60	end
