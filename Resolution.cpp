#include "Resolution.h"
using namespace std;

Resolution::Resolution()
{
    expression="x";
}

Resolution::~Resolution()
{
}

void Resolution::set_expression()
{
    cout << "Veuillez entrer la fonction: " << endl << "   ***log pour logarithme***" << endl << "   ***exp pour exponentielle***" << endl << endl << "-->f(x) = ";
    getline(cin, expression);
}

bool Resolution::est_continuite( double a, double b)
{
    int nb_points = 1000;
    double pas = (b - a) / nb_points;

    for (int i = 0; i <= nb_points; i++) 
    {
        double x = a + i * pas;

        // vérifier que f(x) est un nombre valide (pas infini, pas NaN)
        double val = f(x);
        if (isinf(val) || isnan(val)) return false;
    }
    return true;

}

double Resolution::newton( double a, double b, double epsilon)
{
    if(!est_continuite(a, b))
    {
        cout << "Fonction non continue sur [" << a << ", " << b << "]" << endl;
        exit(1); 
    }
    else cout << "Verification de continuité: faite! " << endl;

    double x_n = a+b / 2, x_n1;

    while(1)
    {
        if(f(x_n) <= epsilon)
            return x_n;
        else
        {
            x_n1 = x_n - (f(x_n)/f_p(x_n));
            x_n = x_n1;
        }
    }
}

double Resolution::dichotomie( double a, double b, double epsilon)
{
    if(!est_continuite(a, b))
    {
        cout << "Fonction non continue sur [" << a << ", " << b << "]" << endl;
        exit(1); 
    }
    else cout << "Verification de continuité: faite! " << endl;

    if (f(a) * f(b) >= 0)
    {
        cout << "f(a) et f(b) doivent avoir des signes opposés." << endl;
        exit(1);
    }

    double m = a;
    int i=0, max_iter = 1000;

    for (int i = 0; i < max_iter; ++i) 
    {
        m = (a + b) / 2.0;

        if ((b - a) / 2.0 < epsilon || f(m) == 0.0)
            break;

        if (f(a) * f(m) < 0)
            b = m;   // La racine est dans [a, m]
        else
            a = m;   // La racine est dans [m, b]
    }

    return m;
}
