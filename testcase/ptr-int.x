
# tac list

0x6338bb1e4110	label main
0x6338bb1e4160	begin int
0x6338bb1e2850	var a
0x6338bb1e2940	var pa
0x6338bb1e2a30	var b
0x6338bb1e2b20	var c
0x6338bb1e2c10	var d
0x6338bb1e2d00	var ptr
0x6338bb1e2fc0	var t0
0x6338bb1e32b0	var t1
0x6338bb1e35a0	var t2
0x6338bb1e3a50	var t3
0x6338bb1e2d70	input a
0x6338bb1e3010	t0 = a + 10
0x6338bb1e3060	b = t0
0x6338bb1e3300	t1 = t0 - 20
0x6338bb1e3350	c = t1
0x6338bb1e35f0	t2 = t1 * 30
0x6338bb1e3640	d = t2
0x6338bb1e36b0	output a
0x6338bb1e3720	output b
0x6338bb1e3790	output c
0x6338bb1e3800	output d
0x6338bb1e38f0	output L1
0x6338bb1e3aa0	t3 = & a
0x6338bb1e3af0	pa = t3
0x6338bb1e3c80	* pa = 111
0x6338bb1e3cf0	output a
0x6338bb1e3db0	ptr = pa
0x6338bb1e3f40	* ptr = 222
0x6338bb1e3fb0	output a
0x6338bb1e4020	output L1
0x6338bb1e41b0	end
