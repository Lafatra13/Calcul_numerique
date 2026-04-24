#include "Resolution.h"
#include "fonction.h"

using namespace std;


double parse_valeur(const string& s, int& i, double x) 
{
    double valeur = 0;

    while(s[i] == ' ') i++;

    // Lire un mot (log, exp, x, ...)
    string mot = "";
    while(i < s.size() && s[i] >= 'a' && s[i] <= 'z') 
    {
        mot += s[i++];
    }

    if (mot == "x") return x;   // <-- la variable

    if (mot == "log" || mot == "exp") 
    {
        while(s[i] == ' ') i++;
        i++; // consomme '('
        valeur = parse_addition(s, i, x);
        while (s[i] == ' ') i++;
        i++; // consomme ')'
        if (mot == "log") return log(valeur);
        if (mot == "exp") return exp(valeur);
    }

    if (mot == "" && s[i] == '(') 
    {
        i++;
        valeur = parse_addition(s, i, x);
        while(s[i] == ' ') i++;
        i++;
        return valeur;
    }

    valeur = 0;
    while(i < s.size() && s[i] >= '0' && s[i] <= '9') 
    {
        valeur = valeur * 10 + (s[i] - '0');
        i++;
    }
    return valeur;
}

double parse_multiplication(const string& s, int& i, double x) 
{
    double result = parse_valeur(s, i, x);

    while(s[i] == ' ') i++;
    while(s[i] == '*' || s[i] == '/') 
    {
        char op = s[i++];
        double rhs = parse_valeur(s, i, x);
        if (op == '*') result = result * rhs;
        if (op == '/') result = result / rhs;
        while(s[i] == ' ') i++;
    }
    return result;
}

double parse_addition(const string& s, int& i, double x) 
{
    double result = parse_multiplication(s, i, x);

    while(s[i] == ' ') i++;
    while(s[i] == '+' || s[i] == '-') 
    {
        char op = s[i++];
        double rhs = parse_multiplication(s, i, x);
        if (op == '+') result = result + rhs;
        if (op == '-') result = result - rhs;
        while(s[i] == ' ') i++;
    }
    return result;
}

double Resolution::f(double x)
{
    int i = 0;

    return parse_addition(expression, i, x);
}
