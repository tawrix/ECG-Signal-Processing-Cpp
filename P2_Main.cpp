#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <array>

// Function to print the first lines of the vector
void printVector(std::vector<std::array<float, 2>> inputData, int maxPrintLines)
{
    for (int i = 0; i < inputData.size() && i < maxPrintLines; i++)
    {
        std::cout << inputData[i][0] << " "
                  << inputData[i][1] << std::endl;
    }
}

// Task 1: Read ECG data from file
std::vector<std::array<float, 2>> readECG(std::string filename)
{
    std::ifstream inputFile(filename);
    std::string line;

    std::vector<std::array<float, 2>> measurements;

    while (std::getline(inputFile, line))
    {
        // Skip comment lines
        if (line[0] == '#')
        {
            continue;
        }

        float time, value;
        std::istringstream iss(line);
        iss >> time >> value;

        std::array<float, 2> measurement = {time, value};
        measurements.push_back(measurement);
    }

    return measurements;
}

// Task 2A: Replace missing values (-1) with 0
std::vector<std::array<float, 2>> replaceMissingValues(
    std::vector<std::array<float, 2>> ecg)
{
    for (int i = 0; i < ecg.size(); i++)
    {
        if (ecg[i][1] == -1)
        {
            ecg[i][1] = 0.0;
        }
    }

    return ecg;
}

// Task 2B: Replace spike artifacts with 0
std::vector<std::array<float, 2>> replaceSpikeArtifacts(
    std::vector<std::array<float, 2>> ecg)
{
    for (int i = 0; i < ecg.size(); i++)
    {
        if (ecg[i][1] < -0.5 || ecg[i][1] > 3.0)
        {
            ecg[i][1] = 0.0;
        }
    }

    return ecg;
}

int main()
{
    std::string filename = "Text.txt";

    // Read ECG data
    std::vector<std::array<float, 2>> measurements = readECG(filename);

    // Replace missing values
    measurements = replaceMissingValues(measurements);

    // Replace spike artifacts
    measurements = replaceSpikeArtifacts(measurements);

    // Print first 10 values
    printVector(measurements, 10);

    return 0;
}