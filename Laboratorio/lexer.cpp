#include"Lexer.h"
#include<cctype>
#include<stdexcept>

bool Lexer::es_Identicador(const string &str)
{

    if(str.empty()||!isalpha(static_cast<unsigned char>(str[0])))
        return false;
    for(char caracter:str)
    {

        unsigned char c=static_cast<unsigned char>(caracter);
        if(!isalpha(c)&&c!='_')
            return false;

    }
    return true;

}

bool Lexer::es_Numero(const string &str)
{

    for(char caracter:str)
    {

        if(!isdigit(caracter))
            return false;

    }
    return true;

}

vector<string>Lexer::splitString(const string &texto)
{

    vector<string>palabras;
    string palabra;
    
    for(size_t recorrido=0;recorrido<texto.length();recorrido++)    
    {

        char caracter=texto[recorrido];

        //1.
        if(isspace(static_cast<unsigned char>(caracter)))
        {

            if(!palabra.empty())
            {

                palabras.push_back(palabra);
                palabra.clear();

            }
            if(caracter=='\n'){
                palabras.push_back("\n");
            }
            continue;


        }
        //2.  
        if(caracter=='"')
        {

            if(!palabra.empty())
            {

                palabras.push_back(palabra);
                palabra.clear();

            }
            string cadena;
            cadena+=caracter;
            recorrido++;

            while(recorrido<texto.length()&&texto[recorrido]!='"')
            {

                cadena+=texto[recorrido];
                recorrido++;

            }
            if(recorrido<texto.length()){
                cadena+=texto[recorrido];
            }
            palabras.push_back(cadena);
            continue;

        }
        //3.
        if(caracter=='#')
        {

            if(!palabra.empty())
            {

                palabras.push_back(palabra);
                palabra.clear();

            }
            while(recorrido<texto.length()&&texto[recorrido]!='\n')
                recorrido++;

            if(recorrido<texto.length())
                palabras.push_back("\n");
            
            continue;
            
        }
        //4.
        if(recorrido+1<texto.length())
        {

            string doble=texto.substr(recorrido,2);
            if(doble=="::"||doble=="&&"||doble=="||"||doble=="<="||doble==">="||doble=="=="||doble=="!=")
            {

                if(!palabra.empty())
                {

                    palabras.push_back(palabra);
                    palabra.clear();

                }
                palabras.push_back(doble);
                recorrido++;
                continue;

            }

        }
        //5.
        if(string("=+-*/<>() ,:@;").find(caracter)!=string::npos)
        {

            if(!palabra.empty())               
            {
                
                palabras.push_back(palabra);
                palabra.clear();

            }
            if(caracter!=' ')
            {
                palabras.push_back(string(1,caracter));
            }
            continue;

        }
        //acumular caracteres
        palabra+=caracter;

    }
    if(!palabra.empty()){
        palabras.push_back(palabra);
    }
    return palabras;

}

vector<Token>Lexer::tokenize(string &texto)
{

    vector<Token>tokens;
    vector<string>palabras=splitString(texto);

    int linea=1,columna=1;
    size_t posicion_fuente=0;

    for(const string& palabra:palabras)
    {

        size_t encontrada=texto.find(palabra,posicion_fuente);
        if(encontrada!=string::npos)
        {

            while(posicion_fuente<encontrada)
            {

                if(texto[posicion_fuente]=='\n')
                {

                    linea++;
                    columna=1;

                }else{

                    columna++;

                }
                posicion_fuente++;

            }

        }
        Token nuevoToken;
        nuevoToken.valor=palabra;
        nuevoToken.linea=linea;
        nuevoToken.columna=columna;

        if(palabra=="\n")
        {

            nuevoToken.tipo=Tipo_de_token::NUEVA_LINEA;
            tokens.push_back(nuevoToken);
            if(encontrada!=string::npos)
            {

                posicion_fuente=encontrada+1;
                linea++;
                columna=1;

            }
            continue;

        }
        if(palabra=="function")
            nuevoToken.tipo=Tipo_de_token::FUNCTION;

        else if(palabra=="return")
            nuevoToken.tipo=Tipo_de_token::RETURN;

        else if(palabra=="end")
            nuevoToken.tipo=Tipo_de_token::END;

        else if(palabra=="for")
            nuevoToken.tipo=Tipo_de_token::FOR;

        else if(palabra=="in")
            nuevoToken.tipo=Tipo_de_token::IN;

        else if(palabra.size()>=2&&palabra.front()=='"'&&palabra.back()=='"'){

            nuevoToken.tipo=Tipo_de_token::CADENA;

        }else if(es_Numero(palabra)){

            nuevoToken.tipo=Tipo_de_token::ENTERO;

        }else if(palabra.find('.')!=string::npos){//numeros decimales

            size_t punto=palabra.find('.');
            if(punto>0&&punto+1<palabra.length()&&es_Numero(palabra.substr(0,punto))&&es_Numero(palabra.substr(punto+1)))
            {

                nuevoToken.tipo=Tipo_de_token::FLOTANTE;

            }else{

                nuevoToken.tipo=Tipo_de_token::DESCONOCIDO;

            }

        }else if(es_Identicador(palabra)){

            nuevoToken.tipo=Tipo_de_token::IDENTIFICADOR;

        }else if(palabra=="=")
            nuevoToken.tipo=Tipo_de_token::IGUAL;

        else if(palabra=="+")
            nuevoToken.tipo=Tipo_de_token::MAS;

        else if(palabra=="-")
            nuevoToken.tipo=Tipo_de_token::MENOS;

        else if(palabra=="*")
            nuevoToken.tipo=Tipo_de_token::ASTERISCO;

        else if(palabra=="/")
            nuevoToken.tipo=Tipo_de_token::DIVISION;

        else if(palabra=="<")
            nuevoToken.tipo=Tipo_de_token::MENOR;

        else if(palabra==">")
            nuevoToken.tipo=Tipo_de_token::MAYOR;

        else if(palabra=="<=")
            nuevoToken.tipo=Tipo_de_token::MENOR_IGUAL;

        else if(palabra==">=")
            nuevoToken.tipo=Tipo_de_token::MAYOR_IGUAL;

        else if(palabra=="==")
            nuevoToken.tipo=Tipo_de_token::IGUAL_IGUAL;

        else if(palabra=="!=")
            nuevoToken.tipo=Tipo_de_token::DISTINTO;

        else if(palabra=="&&")
            nuevoToken.tipo=Tipo_de_token::Y;

        else if(palabra=="||")
            nuevoToken.tipo=Tipo_de_token::O;

        else if(palabra=="::")
            nuevoToken.tipo=Tipo_de_token::DOBLE_DOS_PUNTOS;

        else if(palabra=="(")
            nuevoToken.tipo=Tipo_de_token::ABRIR_PARENTESIS;

        else if(palabra==")")
            nuevoToken.tipo=Tipo_de_token::CERRAR_PARENTESIS;

        else if(palabra==",")
            nuevoToken.tipo=Tipo_de_token::COMA;

        else if(palabra==":")
            nuevoToken.tipo=Tipo_de_token::DOS_PUNTOS;

        else if(palabra==";")
            nuevoToken.tipo=Tipo_de_token::PUNTO_COMA;

        else if(palabra=="@")
            nuevoToken.tipo=Tipo_de_token::ARROBA;

        else
            nuevoToken.tipo=Tipo_de_token::DESCONOCIDO;


        tokens.push_back(nuevoToken);

        //actualizar la ubicacion del fragmento
        if(encontrada!=string::npos){

            for(size_t recorrido=encontrada;recorrido<encontrada+palabra.length();recorrido++)
            {

                if(texto[recorrido]=='\n')
                {

                    linea++;
                    columna=1;

                }else{

                    columna++;

                }

            }
            posicion_fuente=encontrada+palabra.length();

        }
       
    }
    //actualizar la ubicacion del fragmento hasta el final del archivo
    while(posicion_fuente<texto.length())
    {

        if(texto[posicion_fuente]=='\n'){

            linea++;
            columna=1;

        }else{

            columna++;

        }
        posicion_fuente++;

    }

    Token fin;

    fin.valor="";
    fin.tipo=Tipo_de_token::FIN_ARCHIVO;
    fin.linea=linea;
    fin.columna=columna;
    tokens.push_back(fin);

    return tokens;


}