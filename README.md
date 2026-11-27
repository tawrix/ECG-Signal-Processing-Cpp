# ECG Signal Processing and Heart Rate Analysis with C++

A C++ project for processing ECG (Electrocardiogram) signals and estimating heart rate from recorded ECG data.

## Project Overview

This project implements a basic ECG signal processing pipeline using C++. It processes ECG recordings, applies digital filtering, detects signal peaks, and estimates the average heart rate.

## Features

- **ECG Data Loading:** Reads multiple ECG recordings from text files.
- **Data Preprocessing:** Handles missing values and removes spike artifacts.
- **DC Component Removal:** Removes the signal's DC offset.
- **Digital Filtering:** Applies Butterworth IIR filters to process the ECG signal.
- **Peak Detection:** Identifies local maxima in the filtered signal.
- **Heart Rate Estimation:** Calculates an estimated average heart rate in beats per minute (BPM).
- **Data Visualization:** Uses Gnuplot to visualize ECG signals and detected peaks.

## Technologies & Tools

- C++
- Digital Signal Processing (DSP)
- IIR Butterworth Filters
- Gnuplot
- IIR Filter Library

## Project Structure

- `main.cpp` – Main ECG processing implementation
- `ECG_Data/` – ECG input datasets
- `iir1-master/` – IIR filter library
- `plot_command.gp` – Gnuplot commands for visualization

## Processing Pipeline

1. Load ECG recordings.
2. Handle missing values and remove spike artifacts.
3. Remove the DC component.
4. Apply digital filters.
5. Detect ECG peaks.
6. Estimate average heart rate.
7. Visualize the processed signal and detected peaks.

## Learning Objectives

This project provided practical experience with C++ programming, digital signal processing, handling real-world signal data, and implementing basic signal analysis techniques.

#How to Compile 
g++ -std=c++17 main.cpp -o ecg_analysis
./ecg_analysis
