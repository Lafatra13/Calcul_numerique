#include "Resolution.h"
#include "fonction.h"
#include "derivee.h"

using namespace std;

// ----- Structure ----------------------------------------------------

Noeud* creer(string valeur, Noeud* gauche, Noeud* droite) 
{
    Noeud* n = new Noeud;
    n->valeur = valeur;
    n->gauche = gauche;
    n->droite = droite;
    return n;
}

// ----- Parser ----------------------------------------------------

Noeud* p_parse_valeur(const string& s, int& i) 
{
    while(s[i] == ' ') i++;

    // variable x
    if (s[i] == 'x') 
    {
        i++;
        return creer("x");
    }

    // log ou exp
    if (i + 3 <= s.size() && (s.substr(i, 3) == "log" || s.substr(i, 3) == "exp")) 
    {
        string nom = s.substr(i, 3);
        i += 3;
        i++; // saute '('
        Noeud* enfant = p_parse_addition(s, i);
        while(s[i] == ' ') i++;
        i++; // saute ')'
        return creer(nom, enfant);
    }

    // parenthèse
    if (s[i] == '(') 
    {
        i++;
        Noeud* n = p_parse_addition(s, i);
        while(s[i] == ' ') i++;
        i++; // saute ')'
        return n;
    }

    // nombre entier
    string nombre = "";
    while(i < s.size() && (s[i] >= '0' && s[i] <= '9'))
    {
        nombre += s[i++];
    }
    return creer(nombre);
}

Noeud* p_parse_multiplication(const string& s, int& i) 
{
    Noeud* gauche = p_parse_valeur(s, i);

    while(s[i] == ' ') i++;
    while(s[i] == '*' || s[i] == '/') 
    {
        string op(1, s[i++]);
        Noeud* droite = p_parse_valeur(s, i);
        gauche = creer(op, gauche, droite);
        while(s[i] == ' ') i++;
    }
    return gauche;
}

Noeud* p_parse_addition(const string& s, int& i) 
{
    Noeud* gauche = p_parse_multiplication(s, i);

    while(s[i] == ' ') i++;
    while(s[i] == '+' || s[i] == '-') 
    {
        string op(1, s[i++]);
        Noeud* droite = p_parse_multiplication(s, i);
        gauche = creer(op, gauche, droite);
        while (s[i] == ' ') i++;
    }
    return gauche;
}

Noeud* construire(const string& expr) 
{
    int i = 0;
    return p_parse_addition(expr, i);
}

// ----- Vers string ----------------------------------------------------

string vers_string(Noeud* n) 
{
    if (n->gauche == nullptr && n->droite == nullptr)
        return n->valeur;

    if (n->droite == nullptr)
        return n->valeur + "(" + vers_string(n->gauche) + ")";

    return "(" + vers_string(n->gauche) + " " + n->valeur + " " + vers_string(n->droite) + ")";
}

// ----- Dérivation ----------------------------------------------------

Noeud* deriver(Noeud* n) 
{

    // nombre' = 0
    if (n->gauche == nullptr && n->droite == nullptr && n->valeur != "x")
        return creer("0");

    // x' = 1
    if (n->valeur == "x")
        return creer("1");

    // (a + b)' = a' + b'
    if (n->valeur == "+")
        return creer("+", deriver(n->gauche), deriver(n->droite));

    // (a - b)' = a' - b'
    if (n->valeur == "-")
        return creer("-", deriver(n->gauche), deriver(n->droite));

    // (a * b)'
    if (n->valeur == "*") 
    {

        // a * x' = a
        if (n->droite->valeur == "x" && n->gauche->valeur != "x")
            return creer(n->gauche->valeur);

        // x * a' = a
        if (n->gauche->valeur == "x" && n->droite->valeur != "x")
            return creer(n->droite->valeur);

        // cas général : a'*b + a*b'
        return creer("+",
            creer("*", deriver(n->gauche), n->droite),
            creer("*", n->gauche, deriver(n->droite))
        );
    }

    // (a / b)' = (a'*b - a*b') / (b*b)
    if (n->valeur == "/")
        return creer("/",
            creer("-",
                creer("*", deriver(n->gauche), n->droite),
                creer("*", n->gauche, deriver(n->droite))
            ),
            creer("*", n->droite, n->droite)
        );

    // log(u)' = u' / u
    if (n->valeur == "log")
        return creer("/", deriver(n->gauche), n->gauche);

    // exp(u)' = u' * exp(u)
    if (n->valeur == "exp")
        return creer("*", deriver(n->gauche), n);

    return creer("0");
}

// // ----- f' ----------------------------------------------------

double Resolution::f_p(double x)
{
    Noeud* arbre = construire(expression);
    string derivee = vers_string(deriver(arbre));

    int i = 0;

    return parse_addition(derivee, i, x);
}
