PREFIX := .

${PREFIX}/diamond_square: diamond_square.c
	cc -lm -o ${PREFIX}/diamond_square diamond_square.c

clean:
	rm -f ${PREFIX}/diamond_square
