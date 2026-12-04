#include "FiniteFunctions.h"
#pragma once

class Normal : public FiniteFunction {
// Normal function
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


class CauchyLorentz : public FiniteFunction {
// Cauchy-Lorentz function
public:
    //constructors
    CauchyLorentz();  //empty
    CauchyLorentz(double range_min, double range_max, std::string outfile, 
        double gamma = 1.0, double mu = 0.0);
    //setters
    void setGamma(double gamma);
    void setMu(double mu);
    //getters
    double gamma();
    double mu();
    // override member functions
    double callFunction(double x);
    void printInfo();

private:
    //private class members
    double m_gamma;
    double m_mu;
    double cl(double x);
};


class CrystalBall : public FiniteFunction {
// Crystal Ball function
public:
    //constructors
    CrystalBall();  //empty
    CrystalBall(double range_min, double range_max, std::string outfile, 
        double sigma = 1.0, double mu = 0.0,
        double n = 2.0, double alpha = 1.0);
    //setters
    void setSigma(double sigma);
    void setMu(double mu);
    void setN (double n);
    void setAlpha (double alpha);
    //getters
    double sigma();
    double mu();
    double n();
    double alpha();
    // override member functions
    double callFunction(double x);
    void printInfo();

private:
    //private class members
    double m_sigma;
    double m_mu;
    double m_n;
    double m_alpha;
    double cb(double x);
};