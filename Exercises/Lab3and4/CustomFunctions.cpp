#include <cmath>
#include <numbers>  //for getting the value of pi
#include "CustomFunctions.h"


/*
###################
//Normal
###################
*/
//overload constructor
Normal::Normal(double range_min, double range_max, std::string outfile, double sigma, double mu)
    : FiniteFunction(range_min, range_max, outfile){
    m_sigma = sigma;
    m_mu = mu;
}

//setters
void Normal::setSigma(double sigma) {m_sigma = sigma;};
void Normal::setMu(double mu) {m_mu = mu;};

//getters
double Normal::sigma() {return m_sigma;};
double Normal::mu() {return m_mu;};

//functions evaluation
double Normal::normal(double x) {
    double n = (x - m_mu) / m_sigma;
    double exponent = -0.5 * n * n;
    double N = 1.0 / (m_sigma * std::sqrt(2.0 * std::numbers::pi));
    return N * std::exp(exponent);
};
double Normal::callFunction(double x) {return this->normal(x);};

//print
void Normal::printInfo() {
    FiniteFunction::printInfo();
    std::cout << "sigma: " << m_sigma << std::endl;
    std::cout << "mu: " << m_mu << std::endl;
}