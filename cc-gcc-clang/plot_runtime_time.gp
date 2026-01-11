set datafile separator ","
set terminal pngcairo size 1400,900 font "Sans,12"

set output "runtime_time.png"
set title "C Runtime Benchmark – Execution Time"
set ylabel "Time (seconds)"
set xlabel "Test"
set grid ytics

set style data histograms
set style histogram clustered
set style fill solid border -1
set boxwidth 0.8

plot "runtime_results.csv" using 4:xtic(1) title "seconds"
