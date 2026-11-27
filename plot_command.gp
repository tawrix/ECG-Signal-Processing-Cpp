set title 'ECG Data Comparison (Original vs Filtered)'
set xlabel 'Time / Samples'
set ylabel 'Voltage'
set grid
plot 'temp_raw_data.txt' using 1:2 with lines title 'Original Noise Data', \
     'temp_filtered_data.txt' using 1:2 with lines title 'Filtered Data' lc rgb 'red'
pause -1 'Press Enter to exit'
