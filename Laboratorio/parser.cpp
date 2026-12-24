#include"parser.h"
#include<iostream>

using namespace std;


//=======================
//Constructor del parser 
//este recibe la lista de tokens que genero el lexer y la guarda dentro del parser. 
//Deja el cursor (posicion) en 0, es decir, apuntando al primer token
Parser::Parser(const vector<Token>& lista_tokens)
{

    tokens=lista_tokens;
    posicion=0;

}

//este mira el token actual sin avanzar. Se puede llamar muchas veces seguidas y siempre devuelve el mismo token.
//Si el cursor se salio de la lista, devuelve un FIN_ARCHIVO falso, para que el parser nunca lea fuera del vector.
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

//este consume el token actual: lo devuelve y mueve el cursor al siguiente. Asi el parser "avanza" por el codigo.
//nunca avanza mas alla de FIN_ARCHIVO, por eso un ciclo no se puede ir al infinito leyendo despues del final.
Token Parser::getNextToken()
{

    Token actual=getToken();
    if(posicion<tokens.size()&&actual.tipo!=Tipo_de_token::FIN_ARCHIVO)
    {

        posicion++;

    }
    return actual;

}

// ============================================================
// parse_block
// Regla BNF: block ::= { terminator | statement terminator }
// Revisa una SECUENCIA de sentencias, una por linea.
// Se usa en tres lugares: el programa completo, el cuerpo de una
// funcion y el cuerpo de un for.
//  - Si ve un salto de linea o ';' suelto (linea en blanco), lo salta.
//  - Si ve una sentencia, la revisa con parse_statement y luego exige
//    un terminador (salto de linea o ';').
//  - Se detiene al ver "end" o FIN_ARCHIVO, pero NO los consume: de
//    eso se encarga quien lo llamo (function_def o for_stmt).
// La ultima linea del archivo puede no traer salto de linea, por eso
// FIN_ARCHIVO tambien vale como terminador.
// ============================================================
bool Parser::parse_block()
{

    while(getToken().tipo!=Tipo_de_token::END&&getToken().tipo!=Tipo_de_token::FIN_ARCHIVO){

        //leina en blanco o ';' suelto: terminato sin sentencia
        if(getToken().tipo==Tipo_de_token::NUEVA_LINEA||getToken().tipo==Tipo_de_token::PUNTO_COMA){

            getNextToken();
            continue;

        }

    
        if(!parse_statement())
            return false;

        //despues de cada sentencia tiene que venir un terminator
        if(getToken().tipo==Tipo_de_token::NUEVA_LINEA||getToken().tipo==Tipo_de_token::PUNTO_COMA)
        {
            getNextToken();
        }else if(getToken().tipo!=Tipo_de_token::FIN_ARCHIVO){
            return false;
        }
    }
    return true;

}

// ============================================================
// parse_statement
// Regla BNF: statement ::= function_def | for_stmt | return_stmt
//                        | macro_call | expression
// Este decide QUE TIPO de sentencia viene mirando solo el
// primer token (function, for, return, @) y llama a la funcion que
// la revisa. Si no empieza con ninguna palabra especial, es una
// expresion (por ejemplo "n=4" o "println(...)").
// ============================================================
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

// ============================================================
// parse_Program
// Regla BNF: program ::= block
// Es el PUNTO DE ENTRADA del parser. Llama a parse_block para revisar todo el archivo y despues comprueba que
// ya se llego a FIN_ARCHIVO (si sobra algo, por ejemplo un "end" demas, es un error).
// Es la funcion que imprime el mensaje de error: como ninguna funcion
// retrocede el cursor, getToken() aqui es justo el token donde el parser se atoro.
// Devuelve true si el programa completo cumple la gramatica.
// ============================================================
bool Parser::parse_Program()
{

    if(!parse_block())
    {

        Token error=getToken();
        cerr<<"Error sintactico en linea: "<<error.linea<<", columna: "<<error.columna<<". Token: "<<error.valor<<endl;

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

// ============================================================
// parse_function_def
// Regla BNF: function_def ::= "function" identifier "(" [ param_list ] ")"
//                             block "end"
// Este revisa la definicion completa de una funcion:
// palabra function, nombre, parentesis con parametros opcionales,
// el cuerpo (un block) y el "end" que la cierra.
// Ejemplo: function calcular(a::Int,b::Int) ... end
// Si no hay parametros, el parentesis va vacio: calcular_suma()
// ============================================================
bool Parser::parse_function_def()
{

    if(getToken().tipo!=Tipo_de_token::FUNCTION){
        return false;
    }
    getNextToken();

    if(getToken().tipo!=Tipo_de_token::IDENTIFICADOR){
        return false;
    }
    getNextToken();

    if(getToken().tipo!=Tipo_de_token::ABRIR_PARENTESIS){
        return false;
    }
    getNextToken();
    
    //los parametros son opcionales: solo se revisan si no viene ")" de una vez
    if(getToken().tipo!=Tipo_de_token::CERRAR_PARENTESIS){
        if(!parse_param_list()){
            return false;
        }
    }
    if(getToken().tipo!=Tipo_de_token::CERRAR_PARENTESIS){
        return false;
    }
    getNextToken();
    if(!parse_block()){
        return false;
    }

    //parse blokc se detuvo en 'end': aqui se consume
    if(getToken().tipo!=Tipo_de_token::END){
        return false;
    }
    getNextToken();
    return true;
}

// ============================================================
// parse_for_stmt
// Regla BNF: for_stmt ::= "for" identifier "in" range_expr block "end"
// Este revisa un ciclo for: la variable del ciclo, la
// palabra "in", el rango (1:n), el cuerpo (un block) y el "end".
// Ejemplo: for i in 1:n ... end
// ============================================================
bool Parser::parse_for_stmt()
{

    if(getToken().tipo!=Tipo_de_token::FOR){
        return false;
    }
    getNextToken();
    if(getToken().tipo!=Tipo_de_token::IDENTIFICADOR){
        return false;
    }
    getNextToken();
    if(getToken().tipo!=Tipo_de_token::IN){
        return false;
    }
    getNextToken();

    if(!parse_range_expr()){
        return false;
    }
    if(!parse_block()){
        return false;
    }
    if(getToken().tipo!=Tipo_de_token::END){
        return false;
    }
    getNextToken();
    return true;

}

// ============================================================
// parse_return_stmt
// Regla BNF: return_stmt ::= "return" [ expression ]
// Este revisa un return. La expresion es opcional: si
// despues de "return" viene el fin de linea, ';', "end" o el fin del
// archivo, es un return vacio y ya.
// Ejemplo: return a+b
// ============================================================
bool Parser::parse_return_stmt(){

    if(getToken().tipo!=Tipo_de_token::RETURN){
        return false;
    }
    getNextToken();
    Tipo_de_token siguiente=getToken().tipo;
    if(siguiente==Tipo_de_token::NUEVA_LINEA||siguiente==Tipo_de_token::PUNTO_COMA||siguiente==Tipo_de_token::END||siguiente==Tipo_de_token::FIN_ARCHIVO){
        return true;
    }
    return parse_expression();

}

// ============================================================
// parse_macro_call
// Regla BNF: macro_call ::= "@" identifier expression
// este revisa una llamada a macro: el simbolo @, el nombre
// de la macro y la expresion que recibe.
// Ejemplos: @show n    |    @time resultado=calcular_suma(4)
// (el segundo funciona porque una asignacion tambien es expresion)
// ============================================================
bool Parser::parse_macro_call(){

    if(getToken().tipo!=Tipo_de_token::ARROBA){
        return false;
    }
    getNextToken();
    if(getToken().tipo!=Tipo_de_token::IDENTIFICADOR){
        return false;
    }
    getNextToken();
    return parse_expression();

}


// ============================================================
// parse_param_list
// Regla BNF: param_list ::= param { "," param }
// este revisa la lista de parametros de una funcion:
// un parametro y, mientras haya comas, otro parametro mas.
// Ejemplo: a::Int,b::Int
// ============================================================
bool Parser::parse_param_list(){

    if(!parse_param()){
        return false;
    }
    while(getToken().tipo==Tipo_de_token::COMA){
        getNextToken();
        if(!parse_param()){
            return false;
        }
        
    }
    return true;

}

// ============================================================
// parse_param
// Regla BNF: param ::= identifier [ "::" type_name ]
//            type_name ::= identifier
// este revisa UN parametro: su nombre y, si viene "::",
// el nombre del tipo (Int, String, Float64). El tipo es opcional.
// Ejemplos: a::Int    |    n
// ============================================================
bool Parser::parse_param()
{

    if(getToken().tipo!=Tipo_de_token::IDENTIFICADOR)
        return false;
    getNextToken();

    if(getToken().tipo==Tipo_de_token::DOBLE_DOS_PUNTOS) 
    {

        getNextToken();
        if(getToken().tipo!=Tipo_de_token::IDENTIFICADOR){
            return false;
        }
        getNextToken();

    }
    return true;

}

// ============================================================
// parse_arg_list
// Regla BNF: arg_list ::= expression { "," expression }
// este revisa los argumentos de una llamada a funcion:
// una expresion y, mientras haya comas, otra expresion mas.
// Ejemplo: "El factorial de ",n," es: ",resultado
// ============================================================
bool Parser::parse_arg_list(){

    if(!parse_expression()){
        return false;
    }
    while (getToken().tipo==Tipo_de_token::COMA)
    {
        getNextToken();
        if(!parse_expression()){
            return false;
        }
    }
    return true;
    

}

// ============================================================
// parse_expression
// Regla BNF: expression ::= assign_expr | logical_or_expr
// (aqui se llama directo a logical_and porque los ejercicios no usan ||)
//  este es la puerta de entrada a TODAS las expresiones.
// Tiene que decidir entre una asignacion (x=5) y una expresion normal
// (a+b), pero las dos empiezan con un identificador. Por eso mira UN
// token adelante sin avanzar: si el siguiente es "=", es asignacion.
// ============================================================
bool Parser::parse_expression(){

    if(getToken().tipo==Tipo_de_token::IDENTIFICADOR&&posicion+1<tokens.size()&&tokens[posicion+1].tipo==Tipo_de_token::IGUAL){
        return parse_assign_expr();
    }
    return parse_logical_and_expr();

}

// ============================================================
// parse_assign_expr
// Regla BNF: assign_expr ::= identifier "=" expression
// este revisa una asignacion: nombre, signo = y la
// expresion del lado derecho. Como el lado derecho es una expresion
// completa, aqui hay RECURSIVIDAD (puede ser otra asignacion).
// Ejemplos: total=0    |    resultado=factorial_propio(n)
// ============================================================
bool Parser::parse_assign_expr(){

    if(getToken().tipo!=Tipo_de_token::IDENTIFICADOR){
        return false;
    }
    getNextToken();
    if(getToken().tipo!=Tipo_de_token::IGUAL){
        return false;
    }
    getNextToken();
    return parse_expression();

}

// ============================================================
// parse_logical_and_expr
// Regla BNF: logical_and_expr ::= comparison_expr { "&&" comparison_expr }
// este une comparaciones con && (y). Es el nivel de
// precedencia MAS BAJO de los operadores: se evalua al final.
// Ejemplo: n<0&&throw(ArgumentError("..."))
// ============================================================

bool Parser::parse_logical_and_expr(){

    if(!parse_comparasion_expr()){
        return false;
    }
    while (getToken().tipo==Tipo_de_token::Y)
    {
        getNextToken();
        if(!parse_comparasion_expr()){
            return false;
        }
    }
    return true;

}

// ============================================================
// parse_comparasion_expr
// Regla BNF: comparison_expr ::= range_expr [ comp_op range_expr ]
//            comp_op ::= "<" | ">" | "<=" | ">=" | "==" | "!="
// este revisa una comparacion. La comparacion es opcional:
// si despues del primer rango no viene un operador de comparacion,
// la expresion termina ahi.
// Ejemplo: n<0
// ============================================================

bool Parser::parse_comparasion_expr(){

    if(!parse_range_expr()){
        return false;
    }
    Tipo_de_token operador=getToken().tipo;
    if(operador==Tipo_de_token::MENOR||operador==Tipo_de_token::MAYOR||operador==Tipo_de_token::MENOR_IGUAL||operador==Tipo_de_token::MAYOR_IGUAL||operador==Tipo_de_token::IGUAL_IGUAL||operador==Tipo_de_token::DISTINTO){
        getNextToken();
        if(!parse_range_expr()){
            return false;
        }
    }
    return true;

}

// ============================================================
// parse_range_expr
// Regla BNF: range_expr ::= additive_expr [ ":" additive_expr ]
// este revisa un rango. El ":" y el segundo lado son
// opcionales, asi que una suma normal (a+b) tambien pasa por aqui.
// Se usa dentro del for para el rango del ciclo.
// Ejemplo: 1:n
// ============================================================
bool Parser::parse_range_expr(){

    if(!parse_additive_expr()){
        return false;
    }
    if(getToken().tipo==Tipo_de_token::DOS_PUNTOS){
        getNextToken();
        if(!parse_additive_expr()){
            return false;
        }
    }
    return true;

}

// ============================================================
// parse_additive_expr
// Regla BNF: additive_expr ::= mult_expr { ( "+" | "-" ) mult_expr }
// este revisa sumas y restas. Llama primero a mult_expr,
// por eso la multiplicacion tiene MAS precedencia que la suma:
// en a+b*c, b*c se agrupa primero.
// Ejemplos: a+b    |    total+i
// ============================================================
bool Parser::parse_additive_expr(){

    if(!parse_mult_expr()){
        return false;
    }
    while (getToken().tipo==Tipo_de_token::MAS||getToken().tipo==Tipo_de_token::MENOS)
    {
        getNextToken();
        if(!parse_mult_expr()){
            return false;
        }
    }
    return true;
    

}

// ============================================================
// parse_mult_expr
// Regla BNF: mult_expr ::= primary_expr { ( "*" | "/" ) primary_expr }
// este revisa multiplicaciones y divisiones. Es el nivel
// de operadores con MAS precedencia, porque llama directo a
// primary_expr (numeros, variables, llamadas, parentesis).
// Ejemplos: a*b    |    resultado*i
// ============================================================
bool Parser::parse_mult_expr(){

    if(!parse_primary_expr()){
        return false;
    }
    while (getToken().tipo==Tipo_de_token::ASTERISCO||getToken().tipo==Tipo_de_token::DIVISION)
    {
        getNextToken();
        if(!parse_primary_expr()){
            return false;
        }
    }
    return true;
    

}

// ============================================================
// parse_primary_expr
// Regla BNF: primary_expr ::= literal | func_call | identifier
//                           | "(" expression ")"
// este reconoce la pieza MAS BASICA de una expresion:
//  - un literal (entero, flotante o cadena): se consume y listo
//  - un identificador: si el siguiente token es "(" es una llamada a
//    funcion (func_call); si no, es una variable
//  - un parentesis: revisa una expresion completa y exige el ")"
//    (aqui esta la recursividad: expresion dentro de expresion)
// Si es cualquier otra cosa, no es una expresion y devuelve false.
// ============================================================
bool Parser::parse_primary_expr(){

    switch(getToken().tipo){

        case Tipo_de_token::ENTERO:
        case Tipo_de_token::FLOTANTE:
        case Tipo_de_token::CADENA:
            getNextToken();
            return true;

        case Tipo_de_token::IDENTIFICADOR:
            //se mira un token adeltante: identificador + "(" = llamada a funcion
            if(posicion+1<tokens.size()&&tokens[posicion+1].tipo==Tipo_de_token::ABRIR_PARENTESIS){
                return parse_func_call();
            }
            getNextToken();
            return true;

        case Tipo_de_token::ABRIR_PARENTESIS:
            getNextToken();
            if(!parse_expression()){
                return false;
            }
            if(getToken().tipo!=Tipo_de_token::CERRAR_PARENTESIS){
                return false;
            }
            getNextToken();
            return true;

        default:
            return false;

    }

}

// ============================================================
// parse_func_call
// Regla BNF: func_call ::= identifier "(" [ arg_list ] ")"
// este revisa una llamada a funcion: nombre, parentesis
// de apertura, argumentos opcionales y parentesis de cierre.
// Los argumentos son expresiones, asi que una llamada puede llevar
// otra llamada adentro (recursividad).
// Ejemplos: println("hola")    |    throw(ArgumentError("..."))
// ============================================================
bool Parser::parse_func_call(){

    if(getToken().tipo!=Tipo_de_token::IDENTIFICADOR){
        return false;
    }
    getNextToken();
    if(getToken().tipo!=Tipo_de_token::ABRIR_PARENTESIS){
        return false;
    }
    getNextToken();
    if(getToken().tipo!=Tipo_de_token::CERRAR_PARENTESIS){
        if(!parse_arg_list()){
            return false;
        }
    }
    if(getToken().tipo!=Tipo_de_token::CERRAR_PARENTESIS){
        return false;
    }
    getNextToken();
    return true;

}