#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include "Lexer.h"
#include "parser.h"

using namespace std;

string nombreToken(Tipo_de_token tipo)
{
    switch(tipo)
    {
        case Tipo_de_token::FUNCTION: return "FUNCTION";
        case Tipo_de_token::RETURN: return "RETURN";
        case Tipo_de_token::END: return "END";
        case Tipo_de_token::FOR: return "FOR";
        case Tipo_de_token::IN: return "IN";

        case Tipo_de_token::IDENTIFICADOR: return "IDENTIFICADOR";
        case Tipo_de_token::ENTERO: return "ENTERO";
        case Tipo_de_token::FLOTANTE: return "FLOTANTE";
        case Tipo_de_token::CADENA: return "CADENA";

        case Tipo_de_token::IGUAL: return "IGUAL";
        case Tipo_de_token::MAS: return "MAS";
        case Tipo_de_token::MENOS: return "MENOS";
        case Tipo_de_token::ASTERISCO: return "ASTERISCO";
        case Tipo_de_token::DIVISION: return "DIVISION";
        case Tipo_de_token::MENOR: return "MENOR";
        case Tipo_de_token::MAYOR: return "MAYOR";
        case Tipo_de_token::MENOR_IGUAL: return "MENOR_IGUAL";
        case Tipo_de_token::MAYOR_IGUAL: return "MAYOR_IGUAL";
        case Tipo_de_token::IGUAL_IGUAL: return "IGUAL_IGUAL";
        case Tipo_de_token::DISTINTO: return "DISTINTO";
        case Tipo_de_token::Y: return "Y";
        case Tipo_de_token::O: return "O";
        case Tipo_de_token::DOBLE_DOS_PUNTOS: return "DOBLE_DOS_PUNTOS";

        case Tipo_de_token::ABRIR_PARENTESIS: return "ABRIR_PARENTESIS";
        case Tipo_de_token::CERRAR_PARENTESIS: return "CERRAR_PARENTESIS";
        case Tipo_de_token::COMA: return "COMA";
        case Tipo_de_token::DOS_PUNTOS: return "DOS_PUNTOS";
        case Tipo_de_token::ARROBA: return "ARROBA";
        case Tipo_de_token::NUEVA_LINEA: return "NUEVA_LINEA";
        case Tipo_de_token::FIN_ARCHIVO: return "FIN_ARCHIVO";
        case Tipo_de_token::DESCONOCIDO: return "DESCONOCIDO";
        case Tipo_de_token::PUNTO_COMA: return "PUNTO_COMA";

        default: return "SIN_CLASIFICAR";
    }
}

string formatearValor(const Token &t)
{
    if (t.tipo == Tipo_de_token::NUEVA_LINEA) return "\\n";
    if (t.tipo == Tipo_de_token::FIN_ARCHIVO) return "EOF";
    return t.valor;
}

// Quita los espacios del inicio y del final. Tambien quita las comillas que
// pone Windows cuando se copia una ruta con "Copiar como ruta de acceso".
string recortar(string texto)
{
    const string espacios = " \t\r\n";

    size_t inicio = texto.find_first_not_of(espacios);
    if(inicio == string::npos)
        return "";

    size_t fin = texto.find_last_not_of(espacios);
    texto = texto.substr(inicio, fin - inicio + 1);

    if(texto.size() >= 2 &&
       ((texto.front() == '"' && texto.back() == '"') ||
        (texto.front() == '\'' && texto.back() == '\'')))
    {
        texto = texto.substr(1, texto.size() - 2);
    }
    return texto;
}

// Hace todo el trabajo para UN archivo: lo lee, lo tokeniza (lexer),
// muestra la tabla de tokens y lo parsea (parser).
void analizarArchivo(const string &rutaArchivo)
{
    ifstream archivo(rutaArchivo);

    if(!archivo.is_open())
    {
        cerr << "Error: No se pudo abrir el archivo '" << rutaArchivo << "'." << endl;
        return;
    }

    stringstream buffer;
    buffer << archivo.rdbuf();
    string codigo = buffer.str();
    archivo.close();

    Lexer lexer;
    vector<Token> tokens = lexer.tokenize(codigo);

    cout << "\n";
    cout << "===============================================\n";
    cout << "              ANALIZADOR LEXICO                \n";
    cout << "===============================================\n";
    cout << "Archivo: " << rutaArchivo << "\n\n";

    cout << left
         << setw(6) << "N."
         << setw(25) << "TIPO DE TOKEN"
         << setw(20) << "VALOR"
         << setw(10) << "LINEA"
         << "COLUMNA" << endl;

    cout << "---------------------------------------------------------------\n";

    int contador = 1;
    for (const Token &token : tokens)
    {
        cout << left
             << setw(6) << contador++
             << setw(25) << nombreToken(token.tipo)
             << setw(20) << formatearValor(token)
             << setw(10) << token.linea
             << token.columna << endl;
    }

    cout << "---------------------------------------------------------------\n";
    cout << "Total de tokens: " << tokens.size() << endl;
    cout << "===============================================\n\n";

    Parser parser(tokens);

    cout << "===============================================\n";
    cout << "       PRUEBA DE getToken() / getNextToken()   \n";
    cout << "===============================================\n";

    Token peek1 = parser.getToken();
    Token peek2 = parser.getToken();
    cout << "[getToken() 1ra vez]  -> " << nombreToken(peek1.tipo)
         << " (" << formatearValor(peek1) << ")\n";
    cout << "[getToken() 2da vez]  -> " << nombreToken(peek2.tipo)
         << " (" << formatearValor(peek2) << ") [no avanza]\n\n";

    Token consumido = parser.getNextToken();
    Token siguiente = parser.getToken();
    Token consumido2 = parser.getNextToken();
    Token siguiente2 = parser.getToken();

    cout << "[getNextToken()]      -> " << nombreToken(consumido.tipo)
         << " (" << formatearValor(consumido) << ") [consumido]\n";
    cout << "[getToken() despues]  -> " << nombreToken(siguiente.tipo)
         << " * " << formatearValor(siguiente) << " * [ya avanzo]\n\n";


    cout << "[getNextToken()]      -> " << nombreToken(consumido2.tipo)
         << " (" << formatearValor(consumido2) << ") [consumido 3]\n";
    cout << "[getToken() despues]  -> " << nombreToken(siguiente2.tipo)
        << " * " << formatearValor(siguiente2) << " * [ya avanzo por 3 vez]\n\n";




    //USO DEL PARSER================================
    Parser parser_completo(tokens);
    cout << "===============================================\n";
    cout << "              ANALIZADOR SINTACTICO            \n";
    cout << "===============================================\n";

    if(parser_completo.parse_Program()){

        cout << "Analisis sintactico correcto\n";
    }else{
        cout << "Analisis sintactico con errores\n";
    }
}

void mostrarMenu()
{
    cout << "\n===============================================\n";
    cout << "        LEXER Y PARSER - JULIA (SUBCONJUNTO)    \n";
    cout << "===============================================\n";
    cout << "  1. Agregar nombre de archivo para tokenizar y parsear\n";
    cout << "  2. Salir\n";
    cout << "===============================================\n";
    cout << "Elige una opcion: ";
}

int main()
{
    string opcion;

    while(true)
    {
        mostrarMenu();

        //si se cierra la entrada (Ctrl+Z / Ctrl+D) se sale en vez de ciclar para siempre
        if(!getline(cin, opcion))
            break;
        opcion = recortar(opcion);

        if(opcion == "1")
        {
            cout << "Nombre del archivo (ej: ejercicios/1.jl): ";

            string ruta;
            if(!getline(cin, ruta))
                break;
            ruta = recortar(ruta);

            if(ruta.empty())
            {
                cout << "No escribiste ningun nombre de archivo.\n";
                continue;
            }
            analizarArchivo(ruta);

        }else if(opcion == "2"){

            cout << "Saliendo del programa...\n";
            break;

        }else{

            cout << "Opcion no valida. Escribe 1 o 2.\n";

        }
    }
    return 0;
}