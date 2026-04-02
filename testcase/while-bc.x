
# tac list

0x5ec4e9b95880	label main
0x5ec4e9b958d0	begin int
0x5ec4e9b93850	var i
0x5ec4e9b93940	var j
0x5ec4e9b93ca0	var t0
0x5ec4e9b93ff0	var t1
0x5ec4e9b942c0	var t2
0x5ec4e9b94b70	var t3
0x5ec4e9b94e20	var t4
0x5ec4e9b950f0	var t5
0x5ec4e9b93aa0	i = 0
0x5ec4e9b93b10	input j
0x5ec4e9b94780	label L1
0x5ec4e9b93cf0	t0 = (i < j)
0x5ec4e9b94930	ifz t0 goto L2
0x5ec4e9b93da0	output i
0x5ec4e9b94040	t1 = i + 1
0x5ec4e9b94090	i = t1
0x5ec4e9b94310	t2 = (t1 > 10)
0x5ec4e9b94670	ifz t2 goto L4
0x5ec4e9b94400	output L3
0x5ec4e9b94510	goto L2
0x5ec4e9b94620	label L4
0x5ec4e9b947d0	goto L1
0x5ec4e9b948e0	label L2
0x5ec4e9b94a00	output L5
0x5ec4e9b955b0	label L6
0x5ec4e9b94bc0	t3 = (i < j)
0x5ec4e9b95760	ifz t3 goto L7
0x5ec4e9b94c70	output i
0x5ec4e9b94e70	t4 = i + 1
0x5ec4e9b94ec0	i = t4
0x5ec4e9b95140	t5 = (t4 == 12)
0x5ec4e9b954a0	ifz t5 goto L9
0x5ec4e9b95230	output L8
0x5ec4e9b95340	goto L6
0x5ec4e9b95450	label L9
0x5ec4e9b95600	goto L6
0x5ec4e9b95710	label L7
0x5ec4e9b957b0	output L5
0x5ec4e9b95920	end
