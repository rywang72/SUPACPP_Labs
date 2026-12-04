#include <cmath>
#include <numbers>  //for getting the value of pi
#include <stdexcept>  //for setting invalid parameter values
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



/*
###################
//Cauchy-Lorentz
###################
*/
//overload constructor
CauchyLorentz::CauchyLorentz(double range_min, double range_max, std::string outfile, double gamma, double mu)
    : FiniteFunction(range_min, range_max, outfile){
    m_gamma = gamma;
    m_mu = mu;
}

//setters
void CauchyLorentz::setGamma(double gamma) {
    if (gamma <=0.0) {
        throw std::invalid_argument("Gamma must be positive");
    }
    m_gamma = gamma;
};
void CauchyLorentz::setMu(double mu) {m_mu = mu;};

//getters
double CauchyLorentz::gamma() {return m_gamma;};
double CauchyLorentz::mu() {return m_mu;};

//functions evaluation
double CauchyLorentz::cl(double x) {
    double y = (x - m_mu) / m_gamma;
    return 1 / (std::numbers::pi * m_gamma * (1+y*y));
};
double CauchyLorentz::callFunction(double x) {return this->cl(x);};

//print
void CauchyLorentz::printInfo() {
    FiniteFunction::printInfo();
    std::cout << "gamma: " << m_gamma << std::endl;
    std::cout << "x0: " << m_mu << std::endl;
}



/*
###################
//Crystal Ball
###################
*/
//overload constructor
CrystalBall::CrystalBall(double range_min, double range_max, std::string outfile, 
        double sigma, double mu, double n, double alpha)
    : FiniteFunction(range_min, range_max, outfile){
    m_sigma = sigma;
    m_mu = mu;
    m_n = n;
    m_alpha = alpha;
}

//setters
void CrystalBall::setSigma(double sigma) {m_sigma = sigma;};
void CrystalBall::setMu(double mu) {m_mu = mu;};
void CrystalBall::setN(double n) {
    if (n <= 1.0) {
        throw std::invalid_argument("n must be larger than 1");
    }
    m_n = n;
};
void CrystalBall::setAlpha(double alpha) {
    if (alpha <= 0.0) {
        throw std::invalid_argument("alpha must be positive");
    }
    m_alpha = alpha;
};

//getters
double CrystalBall::sigma() {return m_sigma;};
double CrystalBall::mu() {return m_mu;};
double CrystalBall::n() {return m_n;};
double CrystalBall::alpha() {return m_alpha;};

//functions evaluation
double CrystalBall::cb(double x) {
    double a = std::abs(m_alpha);
    double na = m_n / a;
    double A = pow(na, m_n) * std::exp(-0.5 * a * a);
    double B = na - a;
    double C = na * 1/(m_n-1) * std::exp(-0.5 * a * a);
    double D = std::sqrt(std::numbers::pi/2) * (1 + std::erf(a/std::sqrt(2)));
    double N = 1 / (m_sigma * (C+D));
    double y = (x - m_mu) / m_sigma;
    if (y > -m_alpha) {
        return N * std::exp(-0.5*y*y);
    }
    else {
        return N * A * pow((B - y), -m_n);
    }
};
double CrystalBall::callFunction(double x) {return this->cb(x);};

//print
void CrystalBall::printInfo() {
    FiniteFunction::printInfo();
    std::cout << "sigma: " << m_sigma << std::endl;
    std::cout << "xbar: " << m_mu << std::endl;
    std::cout << "n: " << m_n << std::endl;
    std::cout << "alpha: " << m_alpha << std::endl;
}
