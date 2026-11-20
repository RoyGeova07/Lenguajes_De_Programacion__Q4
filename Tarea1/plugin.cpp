#include<iostream>
using namespace std;

/*

    para generar plugin: g++ -shared -static plugin.cpp -o plugin.dll

*/

//sin esto la DLL se genera pero no exporta nada y el main no podria encontrar las funciones
#define EXPORT extern "C" __declspec(dllexport)

EXPORT void hola()
{

    cout<<"Hola desde la biblioteca dinamica"<<endl;

}

EXPORT void adios()
{

    cout<<"Adios desde la biblioteca dinamica"<<endl;

}

EXPORT void info()
{

    cout<<"Soy un plugin"<<endl;

}

EXPORT void mensaje()
{

    cout<<"Soy una biblioteca que se carga mientras el programa corre"<<endl;

}

EXPORT void fin()
{

    cout<<"Nos vemos"<<endl;

}