#!/bin/sh

# Number of sample data and its path
TESTNO=9
TPATH="public"
PROGNAME="main"
for i in $(seq -f "%02g" 0 $TESTNO)
do
	echo TESTING input $i ...
	./$PROGNAME x < $TPATH/pub${i}.in > t_out.txt 
	diff -w t_out.txt $TPATH/pub${i}.out
done
