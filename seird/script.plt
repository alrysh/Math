
set terminal pngcairo enhanced font "Arial,12" size 1800,900
set output 'seird2.png'

set title "SEIRD Model" font "Arial,16"
set xlabel "Day" font "Arial,12"
set grid xtics ytics
set decimal locale
set format y "%'g"

set ytics nomirror
set y2tics
set ylabel "Population (E,I,D)" font "Arial,12" 
set y2label "Recovered (R)" font "Arial,12"

set xrange [0:90]
set yrange [0:500]     # Для E, I, D
set y2range [0:80000]  # Для R

set style line 1 lc rgb '#9467BD' lw 3 
set style line 2 lc rgb '#D62728' lw 3 
set style line 3 lc rgb '#2CA02C' lw 3  
set style line 4 lc rgb '#FF7F0E' lw 3 

set logscale y
set yrange [1:100000]
plot 'result0.dat' using 0:2 with lines ls 1 title "Exposed (E)", \
     '' using 0:3 with lines ls 2 title "Infectious (I)", \
     '' using 0:4 with lines ls 3 title "Recovered (R)", \
     '' using 0:5 with lines ls 4 title "Deceased (D)"