#include <iostream>
#include <fstream>
#include <vector>
#include "FiniteFunctions.h"
#include "CustomFunctions.h"


// define
std::vector<double> data;
std::string line;
std::string inputfile = "Outputs/data/MysteryData11261.txt";
std::ifstream data_file(inputfile);
double low_x = -10.0;
double high_x = 10.0;


// read input
int main(){
    if (!data_file.is_open()) {
        std::cout << "Error occurs at opening the file: " << inputfile << std::endl;
        std::cout << "Empty input data returned!" << std::endl;
        return {};
    } 

    while(std::getline(data_file, line)){
        std::stringstream ssline(line);  //convert to input stream type

        std::string x;
        std::getline(ssline, x);
        data.push_back(std::stod(x));
    }
    data_file.close();

    // call function
    CauchyLorentz func(low_x, high_x, "CauchyTest", 1.5, -2.0);

    std::cout << func.callFunction(0.0) << std::endl;
    std::cout << func.integral(10000) << std::endl;

    func.printInfo();
    func.plotFunction();
    func.plotData(data, 50, true);

    // sampling with metropolis algorithm
    std::vector<double> samples = func.sampling(10000, 1.0);
    func.plotData(samples, 50, false);

    return 0;
}
