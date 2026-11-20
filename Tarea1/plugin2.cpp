#include<iostream>
using namespace std;

/*

    plugin de prueba: solo tiene 2 de los 5 metodos del main (hola y fin) y uno extra que el main no usa
    para generar: g++ -shared -static plugin2.cpp -o plugin2.dll

*/

#define EXPORT extern "C" __declspec(dllexport)

EXPORT void hola()
{

    cout<<"Hola desde el plugin 2"<<endl;

}

EXPORT void fin()
{

    cout<<"Fin del plugin 2"<<endl;

}

EXPORT void extra()
{

    cout<<"Este metodo no esta en la lista del main, no se ejecuta"<<endl;

}