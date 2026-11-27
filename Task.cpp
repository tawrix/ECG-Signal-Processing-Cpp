#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <array>

// function printVector

void printVector(std::vector<std::array<float, 2>> inputData, int maxPrintLines)
{
    for (int i = 0; (i < inputData.size()) && (i < maxPrintLines); i++)
        std::cout << inputData[i][0] << " " << inputData[i][1] << std::endl;
}

int main()
{

    std::string filename = "text.txt"; // name of the file
    std::ifstream inputFile(filename);     // input file stream
    std::string line;

    std::vector<std::array<float, 2>> measurements;

    while (std::getline(inputFile, line))
    {
        // Skip non-data lines
        if (line[0] == '#')
        {
            continue;
        }

        // data lines are in string format: "time value"
        float value1, value2;
        std::istringstream iss(line);
        iss >> value1 >> value2;

        // store the values in a 2D array
        std::array<float, 2> measurement = {value1, value2};
        measurements.push_back(measurement);
    }
    printVector(measurements, 10);

    return 0;
}