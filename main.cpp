#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <array>

// Define a constant PRINTALL
#define PRINTALL -1

using namespace std;

// Function "plotData" plots one vector given by the parameter data using gnuplot
void plotData(const vector<array<float, 2>> &data)
{
    // Open a pipe to gnuplot
    FILE *gp = _popen("gnuplot -persistent", "w");
    if (!gp)
    {
        perror("popen");
        return;
    }

    // Set up gnuplot
    fprintf(gp, "set title 'ECG Data'\n");
    fprintf(gp, "set xlabel 'Time (s)'\n");
    fprintf(gp, "set ylabel 'Amplitude (mV)'\n");
    fprintf(gp, "set grid\n");
    fprintf(gp, "plot '-' with lines lt rgb 'blue' lw 1 title 'ECG Data'\n");

    // Write the values of data to gnuplot
    for (const auto &value : data)
    {
        fprintf(gp, "%f %f\n", value[0], value[1]);
    }
    fprintf(gp, "e\n");

    fflush(gp);
    _pclose(gp);
}

// Function "printVector" to print a vector of arrays
void printVector(const vector<array<float, 2>> &inputData, int maxPrintLines = PRINTALL)
{
    int lines = maxPrintLines;
    // If maxPrintLines is PRINTALL or greater than the size of inputData, set it to the size of inputData
    if ((lines == PRINTALL) || (lines > inputData.size()))
        lines = inputData.size();

    for (int i = 0; i < lines; i++)
        cout << i << ": " << inputData[i][0] << " " << inputData[i][1] << std::endl;
}

// Function "readData" to read data from a file into a vector of arrays
vector<array<float, 2>> readData(string filename)
{
    ifstream inputFile(filename);
    string line;
    vector<array<float, 2>> data;

    int skipLine = 4;

    while (getline(inputFile, line))
    {
        // Skip the first 4 lines
        if (skipLine > 0)
        {
            skipLine--;
            continue;
        }

        float value1, value2;
        // Use istringstream to parse the line into two float values
        istringstream iss(line);
        if (iss >> value1 >> value2)
        {
            // Create an array from the two float values and add it to the vector data
            array<float, 2> valueLine = {value1, value2};
            data.push_back(valueLine);
        }
    }
    return data;
}

// Function "FileExists" to check if a file exists
bool FileExists(const string &filename)
{
    ifstream file(filename);
    return file.is_open() && file.good();
}

// Task 2.1: Function to detect peaks higher than 0.5 mV using a local maximum approach
vector<array<float, 2>> estimatePeaks(const vector<array<float, 2>> &ecgData)
{
    vector<array<float, 2>> peaks;
    
    // We need at least 3 points to determine a local maximum
    if (ecgData.size() < 3) return peaks;

    for (size_t i = 1; i < ecgData.size() - 1; ++i)
    {
        float currentVal = ecgData[i][1];
        float prevVal = ecgData[i - 1][1];
        float nextVal = ecgData[i + 1][1];

        // Check if it is a local maximum and above the 0.5 mV threshold
        if (currentVal > prevVal && currentVal > nextVal && currentVal > 0.5f)
        {
            peaks.push_back(ecgData[i]);
        }
    }
    return peaks;
}

// Task 2.2: Function to calculate the estimated heart rate in beats per minute (bpm)
float estimateHeartRate(const vector<array<float, 2>> &peaks, float totalTimeSeconds)
{
    if (totalTimeSeconds <= 0 || peaks.empty()) return 0.0f;
    
    // (Number of beats / total time in seconds) * 60 seconds/minute
    float heartRate = (static_cast<float>(peaks.size()) / totalTimeSeconds) * 60.0f;
    return heartRate;
}

// Task 3: Function to visualize the ECG signal and mark detected peaks with red circles
void visualizePeaks(const vector<array<float, 2>> &ecgData, const vector<array<float, 2>> &peaks)
{
    FILE *gp = _popen("gnuplot -persistent", "w");
    if (!gp)
    {
        perror("popen");
        return;
    }

    // Set up gnuplot window
    fprintf(gp, "set title 'ECG Signal with Detected Peaks'\n");
    fprintf(gp, "set xlabel 'Time (s)'\n");
    fprintf(gp, "set ylabel 'Amplitude (mV)'\n");
    fprintf(gp, "set grid\n");
    
    // Plotting two datasets: the continuous blue line and the red peak points (pt 6 is an open circle)
    fprintf(gp, "plot '-' with lines lt rgb 'blue' lw 1 title 'ECG Signal', \\\n");
    fprintf(gp, "     '-' with points pt 6 ps 1.5 lt rgb 'red' lw 2 title 'Detected Peaks'\n");

    // Pass the main ECG data points
    for (const auto &value : ecgData)
    {
        fprintf(gp, "%f %f\n", value[0], value[1]);
    }
    fprintf(gp, "e\n");

    // Pass the peak data points
    for (const auto &peak : peaks)
    {
        fprintf(gp, "%f %f\n", peak[0], peak[1]);
    }
    fprintf(gp, "e\n");

    fflush(gp);
    _pclose(gp);
}

int main()
{
    string filename = "Text.txt"; // Specify the filename

    // Check if the file exists
    if (!FileExists(filename))
    {
        cout << "File can't be opened: " << filename << endl;
        return 1; // Exit if file does not exist
    }

    // Read data from the file into a vector of arrays
    vector<array<float, 2>> data = readData(filename);
    cout << "Total data points read: " << data.size() << endl;

    // Task 2.1: Detect peaks in the signal
    vector<array<float, 2>> peaks = estimatePeaks(data);
    cout << "Number of detected peaks: " << peaks.size() << endl;
    
    // Print out the first 10 peaks for verification
    cout << "\n--- First 10 Detected Peaks ---" << endl;
    printVector(peaks, 10);

    // Task 2.2: Estimate Heart Rate (assuming the signal duration is 10 seconds)
    float totalDuration = 10.0f; 
    float bpm = estimateHeartRate(peaks, totalDuration);
    cout << "\nEstimated Heart Rate: " << bpm << " bpm" << endl;

    // Task 3: Visualize the ECG signal along with the detected peaks
    visualizePeaks(data, peaks);

    return 0;
}
//g++ -o ecg_analysis main.cpp
//./ecg_analysis