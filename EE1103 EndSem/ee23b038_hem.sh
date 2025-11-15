#!/bin/bash
path="./OutPut.txt"
gcc ee23b038_hem.c -o OutPut.txt
for n in {2..10};
do
    num1=$(exec "$path" $n)
    num2=$(exec "$path" $(($n+1)))
    ratio=$(echo "scale=10; $num2 / $num1" | bc)
    echo "$n $num1 $ratio" >>  ee23b038_hem.txt
done
touch ee23b038_hem.gp
echo "set y2tics 0,0.25" >> ee23b038_hem.gp
echo "set ytics nomirror" >> ee23b038_hem.gp
echo "set xrange [0:10]" >> ee23b038_hem.gp
echo "set xlabel 'i'" >> ee23b038_hem.gp
echo "set ylabel 'ith value'" >> ee23b038_hem.gp
echo "set y2label 'ratio'" >> ee23b038_hem.gp
echo "plot 'ee23b038_hem.txt' u 1:3 w lines linetype 1 axes x1y2, 'ee23b038_hem.txt' u 1:2 w lines linetype 2 axes x1y1" >> ee23b038_hem.gp
gnuplot ee23b038_hem.gp
rm ee23b038_hem.gp


