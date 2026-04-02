
# tac list

0x568b85ee2630	label main
0x568b85ee2680	begin int
0x568b85ee1850	var i
0x568b85ee1940	var j
0x568b85ee1a30	var k
0x568b85ee1ca0	var t0
0x568b85ee2340	var t1
0x568b85ee1aa0	input i
0x568b85ee1b10	input j
0x568b85ee1cf0	t0 = (i == j)
0x568b85ee2140	ifz t0 goto L3
0x568b85ee1de0	output L1
0x568b85ee2190	goto L4
0x568b85ee1fe0	label L3
0x568b85ee1ed0	output L2
0x568b85ee20f0	label L4
0x568b85ee2390	t1 = i + j
0x568b85ee23e0	k = t1
0x568b85ee2450	output k
0x568b85ee2540	output L5
0x568b85ee26d0	end
