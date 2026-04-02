# arithmetic.s: simple arithmetic demo
# compute (((10 + 3) * 2) - 5) / 3 and print the integer result

LOD R0, 10      # R0 = 10
LOD R1, 3       # R1 = 3
ADD R0, R1      # R0 = R0 + R1 -> 13
MUL R0, 2       # R0 = R0 * 2  -> 26
SUB R0, 5       # R0 = R0 - 5  -> 21
DIV R0, R1      # R0 = R0 / R1  -> 7

# move result into R15 for output
LOD R15, 0      # clear R15
ADD R15, R0     # R15 = R15 + R0 -> result in R15

OTI             # print integer in R15
LOD R15, 10     # newline char
OTC             # print newline
END
