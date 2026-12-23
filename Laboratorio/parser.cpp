#include"parser.h"
#include<iostream>

using namespace std;

Parser::Parser(const vector<Token>& lista_tokens)
{

    tokens=lista_tokens;
    posicion=0;

}

Token Parser::getToken()
{

    if(posicion<tokens.size())
        return tokens[posicion];

    Token fin;
    fin.valor="";
    fin.tipo=Tipo_de_token::FIN_ARCHIVO;
    fin.linea=0;
    fin.columna=0;


    return fin;

}


Token Parser::getNextToken()
{

    Token actual=getToken();
    if(posicion<tokens.size()&&actual.tipo!=Tipo_de_token::FIN_ARCHIVO)
    {

        posicion++;

    }
    return actual;

}

bool Parser::parse_block()
{

    while(getToken().tipo!=Tipo_de_token::FIN_ARCHIVO&&getToken().tipo==Tipo_de_token::PUNTO_COMA){

        getNextToken();
        continue;

    }
    if(!parse_statement())
        return false;

    if(getToken().tipo==Tipo_de_token::NUEVA_LINEA||getToken().tipo==Tipo_de_token::PUNTO_COMA)
    {
        getNextToken();
    }else{
        return false;
    }
    return true;

}

bool Parser::parse_statement()
{

    switch(getToken().tipo)
    {

        case Tipo_de_token::FUNCTION:
            return parse_function_def();

        case Tipo_de_token::FOR:
            return parse_for_stmt();

        case Tipo_de_token::RETURN:
            return parse_return_stmt();

        case Tipo_de_token::ARROBA:
            return parse_macro_call();

        default:
            return parse_expression();

    }

}

bool Parser::parse_Program()
{

    if(!parse_block())
    {

        Token error=getToken();
        cerr<<"Error sintactico en linea"<<error.linea<<", columna "<<error.columna<<". Token: "<<error.valor<<endl;

        return false;

    }
    if(getToken().tipo!=Tipo_de_token::FIN_ARCHIVO)
    {

        Token error=getToken();
        cerr<<"Error: se esperaba el fin del archivo."<<"Linea: "<<error.linea<<", columna: "<<error.columna<<endl;

        return false;

    }
    return true;

}

bool Parser::parse_param()
{

    if(getToken().tipo==Tipo_de_token::IDENTIFICADOR)
        return false;
    getNextToken();

    if(getToken().tipo==Tipo_de_token::DOBLE_DOS_PUNTOS) 
    {

        getNextToken();
        if(getToken().tipo!=Tipo_de_token::IDENTIFICADOR)
            return false;
        
        getNextToken();

    }
    return true;

}


bool Parser::parse_function_def(){return false;}
bool Parser::parse_for_stmt(){return false;}
bool Parser::parse_return_stmt(){return false;}
bool Parser::parse_macro_call(){return false;}
bool Parser::parse_expression(){return false;}