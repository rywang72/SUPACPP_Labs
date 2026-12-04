#include <iostream>
#include <fstream>
#include <vector>
#include "FiniteFunctions.h"


// define
std::vector<double> data;
std::string line;
std::string inputfile = "Outputs/data/MysteryData11261.txt";
std::ifstream data_file(inputfile);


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


    // test the function
    FiniteFunction func(-10.0, 10.0, "testplot");

    func.integral(10000);
    func.printInfo();

    func.plotData(data, 40);
    func.plotFunction();

    return 0;
}
