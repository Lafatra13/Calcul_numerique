#ifndef DERIVEE_H
#define DERIVEE_H

#include <string>
using namespace std;

struct Noeud 
{
    string valeur;
    Noeud* gauche;
    Noeud* droite;
};

Noeud* creer(string valeur, Noeud* gauche = nullptr, Noeud* droite = nullptr);
Noeud* p_parse_addition(const string& s, int& i);
Noeud* p_parse_valeur(const string& s, int& i); 
Noeud* p_parse_multiplication(const string& s, int& i); 
Noeud* construire(const string& expr);
string vers_string(Noeud* n);
Noeud* deriver(Noeud* n);

#endif