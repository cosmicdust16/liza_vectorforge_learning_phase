#pragma once
#include <iostream>
#include <math.h>
#include <string>
#include <vector>
using namespace std;
class DistanceMetric{
    public:
        virtual double calculate(const vector<double>& first, const vector<double>& second) const =  0;
        //virtual allows for runtime polymorphism
        virtual string name() const = 0;
};
class L2Distance: public DistanceMetric{
    public:
        double calculate(const vector<double>& first, const vector<double>& second) const override;
        string name() const override; 
};
class Cosine: public DistanceMetric{
    public:
        double calculate(const vector<double>& first, const vector<double>& second) const override;
        string name() const override; 
};
class DotProduct: public DistanceMetric{
    public:
        double calculate(const vector<double>& first, const vector<double>& second) const override;
        string name() const override; 
};