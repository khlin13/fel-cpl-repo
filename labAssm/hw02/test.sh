#!/bin/sh

# Number of sample data and its path
TESTNO=9
TPATH="public"
for i in $(seq -f "%02g" 0 $TESTNO)
do
	echo TESTING input $i ...
	echo - - - - - - - - - - - - - - - - - -
	echo ------- testing decimal ----------- 
	./a.out d < $TPATH/pub${i}.in > t_out.txt 
	diff -w t_out.txt $TPATH/pub${i}.out.d
	echo ------- testing octal -------------
	./a.out o < $TPATH/pub${i}.in > t_out.txt 
	diff -w t_out.txt $TPATH/pub${i}.out.o
	echo ------- testing hexadecimal -------
	./a.out x < $TPATH/pub${i}.in > t_out.txt 
	diff -w t_out.txt $TPATH/pub${i}.out.x
	echo -----------------------------------
done
