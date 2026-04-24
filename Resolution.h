#ifndef RESOLUTION_H
#define RESOLUTION_H

#include <iostream>
#include <string>
#include <cmath>
#include <functional>
#include <cstdlib>

class Resolution 
{
    private:
        std::string expression;

    public:
        Resolution();
        ~Resolution();
        void set_expression();
        double f(double x);        
        double f_p(double x);

        bool est_continuite(double a, double b);
        double newton( double a, double b, double epsilon = 1e-8);
        double dichotomie( double a, double b, double epsilon = 1e-8);
};


#endif
