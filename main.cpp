#include "Resolution.h"

using namespace std;

int main()
{
    Resolution resolution;
    resolution.set_expression();

    double a, b;

    cout <<  endl << " Resolution de f(x)=0 " << endl << "Entrer l'intervalle [a, b]" << endl << "a = "; 
    cin >> a;
    cout << "b = ";
    cin >> b;

    cout << "Par la methode de Newton-Raphson : " << resolution.newton(a, b) << endl << endl;
    cout << "Par la methode de Dichotomie : " << resolution.dichotomie(a, b) << endl;
    
    return(0);
}