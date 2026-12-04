#include "FiniteFunctions.h"
#pragma once

class Normal : public FiniteFunction {

public:
    //constructors
    Normal();  //empty
    Normal(double range_min, double range_max, std::string outfile, 
        double sigma = 1.0, double mu = 0.0);  //overload
    //setters
    void setSigma(double sigma);
    void setMu(double mu);
    //getters
    double sigma();
    double mu();
    // override member functions
    double callFunction(double x);
    void printInfo();

private:
    //private class members
    double m_sigma;
    double m_mu;
    double normal(double x);
};