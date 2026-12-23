#pragma once
#include<string>
using namespace std;


enum class Tipo_de_token
{

    FUNCTION,
    RETURN,
    END,
    FOR,
    IN,

    IDENTIFICADOR,// show, time
    ENTERO,
    FLOTANTE,
    CADENA,

    IGUAL,//=
    MAS,//+
    MENOS,//-
    ASTERISCO,//*
    DIVISION,//  /
    MENOR, // <
    MAYOR, // >
    MENOR_IGUAL,// <=
    MAYOR_IGUAL,// >=
    IGUAL_IGUAL,// ==
    DISTINTO, // !=
    Y, //&&
    DOBLE_DOS_PUNTOS,// ::
    O,// ||

    ABRIR_PARENTESIS,// (
    CERRAR_PARENTESIS,// )
    COMA, // ,
    DOS_PUNTOS,// : 
    ARROBA, // @

    NUEVA_LINEA,
    FIN_ARCHIVO,
    DESCONOCIDO,
    PUNTO_COMA,//;

};


struct Token
{
    
    string valor;
    Tipo_de_token tipo;

    int linea;
    int columna;

};
