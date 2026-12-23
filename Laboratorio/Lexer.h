#pragma once
#include<string>
#include<vector>
#include"Token.h"

using namespace std;

class Lexer{

private:
    
public:
    

    vector<Token>tokenize(string &texto);
    vector<string>splitString(const string &texto);
    bool es_Numero(const string &str);
    bool es_Identicador(const string &str);

};
