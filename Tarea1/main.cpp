#include<iostream>
#include<windows.h>
#include<string>
#include<vector>
using namespace std;

//tipo de las funciones del plugin: sin parametros
typedef void(*Func_simple)();

//estado del plugin cargado actualmente, solo puede haber uno a la vez
HMODULE libreria=nullptr;
string ruta_actual="";
vector<string>funciones;

bool hay_plugin()
{

    return libreria!=nullptr;

}

//permite rutas con espacios
string leer_linea(const string& mensaje)
{

    string text;
    cout<<mensaje;
    getline(cin,text);
    return text;

}

//(por si la ruta se copia con comillas)
string quitar_comillas(string s)
{

    if(s.size()>=2&&s.front()=='"'&&s.back()=='"')
    {

        s=s.substr(1,s.size()-2);

    }
    return s;

}

//"reflexion": C++ no la tiene, asi que se lee la tabla de exportaciones del .dll
//un .dll es un archivo PE( formato estandar de archivo ejecutable, bibliotecas y controladores utilizado por los sistemas operativos Windows de 32 y 64 bits)
//y su cabecera guarda los nombres de todo lo que exporta
vector<string> leer_exportadas(HMODULE modulo)
{

    //vector para la cantidad de funciones que puede tener un .dll
    vector<string> nombres;
    //sirve para tratar esa direccion como puntero de bytes
    BYTE* base=reinterpret_cast<BYTE*>(modulo);

    //me sirve para reconocer el archivo
    //y sirve para saber cuantos bytes del inicio esta la cabecera de windows
    IMAGE_DOS_HEADER* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    //identifica que el archivo tiene el contenedor con MS-DOS(administrador de archivos)
    if(dos->e_magic!=IMAGE_DOS_SIGNATURE)
    {

        return nombres;

    }

    //es un puntero a una estructura que contiene la informacion principal de un archivo ejecutable de windows: .exe y .dll
    IMAGE_NT_HEADERS* nt=reinterpret_cast<IMAGE_NT_HEADERS*>(base+dos->e_lfanew);//desplazamiento
    if(nt->Signature!=IMAGE_NT_SIGNATURE)//quiero ver si se confirma con el formato interno moderno de windows 
    {

        return nombres;

    }

    //es un puntero a una estructura que contiene informacion de todas las funciones y variables que un archivo ejecutable (generalmente un dll)
    IMAGE_DATA_DIRECTORY dir=nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT];
    if(dir.VirtualAddress==0||dir.Size==0)
    {

        return nombres;//el .dll no exporta nada

    }

    //se usa puntero 
    IMAGE_EXPORT_DIRECTORY* exp=reinterpret_cast<IMAGE_EXPORT_DIRECTORY*>(base+dir.VirtualAddress);
    //contiene los nombres, si no las posiciones donde esta escrito cada nombre
    DWORD* tabla_nombres=reinterpret_cast<DWORD*>(base+exp->AddressOfNames);

    //leer cada nombre guardado 
    for(DWORD i=0;i<exp->NumberOfNames;i++)
    {

        nombres.push_back(reinterpret_cast<char*>(base+tabla_nombres[i]));

    }
    return nombres;

}

void liberar_plugin()
{

    if(!hay_plugin())
    {

        return;

    }
    FreeLibrary(libreria);
    cout<<"\nPlugin liberado de memoria: "<<ruta_actual<<"\n";

    libreria=nullptr;
    ruta_actual="";
    funciones.clear();

}

void cargar_plugin()
{

    if(hay_plugin())
    {

        cout<<"\nPlugin actual: "<<ruta_actual<<" (se reemplazara por el nuevo)\n";

    }
    string ruta=quitar_comillas(leer_linea("Ruta del .dll (ej: plugin.dll): "));
    if(ruta.empty())
    {

        cout<<"\nNo escribiste ninguna ruta.\n";
        return;

    }

    //carga la libreria dinamica en tiempo de ejecucion 
    HMODULE temp=LoadLibraryA(ruta.c_str());//convierte a un puntero de cadena char, que es lo que pode el load
    if(!temp)
    {

        //error 126: no se encontro el modulo, error 193: arquitectura incorrecta (32 vs 64 bits)
        //si falla, el plugin anterior se queda cargado
        cout<<"\nNo se pudo cargar '"<<ruta<<"' (error "<<GetLastError()<<").\n";
        return;

    }

    //el nuevo se cargo bien: ahora si se elimina el anterior
    liberar_plugin();

    libreria=temp;
    ruta_actual=ruta;
    funciones=leer_exportadas(libreria);
    cout<<"\nPlugin cargado correctamente: "<<ruta_actual<<"\n";
    cout<<"Funciones encontradas: "<<funciones.size()<<"\n";

}

void inspeccionar_plugin()
{

    if(!hay_plugin())
    {

        cout<<"\nNo hay plugin cargado. Use la opcion 1.\n";
        return;

    }
    if(funciones.empty())
    {

        cout<<"\nEste plugin no tiene funciones.\n";
        return;

    }
    cout<<"\nFunciones de "<<ruta_actual<<":\n";
    for(size_t i=0;i<funciones.size();i++)
    {

        cout<<"  "<<i+1<<". "<<funciones[i]<<"\n";

    }

}

//ejecuta todas las funciones que el plugin exporta (las mismas que muestra la opcion 2)
void ejecutar_metodos()
{

    if(!hay_plugin())
    {

        cout<<"\nNo hay ningun plugin cargado. Usa la opcion 1.\n";
        return;

    }
    if(funciones.empty())
    {

        cout<<"\nEste plugin no tiene funciones para ejecutar.\n";
        return;

    }

    cout<<"\nEjecutando metodos...\n";
    for(size_t i=0;i<funciones.size();i++)
    {

        //getProcAddress, obtiene en tiempo de ejecucion la direccion de memoria de una funcion o variable exportada dentro de una dll
        FARPROC direccion=GetProcAddress(libreria,funciones[i].c_str());
        if(direccion)
        {

            Func_simple funcion=reinterpret_cast<Func_simple>(reinterpret_cast<void*>(direccion));
            funcion();

        }
        //si no se encuentra no pasa nada, sigue con la siguiente

    }

}

int main()
{

    string opcion;

    do{

        cout<<"\n=====Gestor de plugins======\n";
        if(hay_plugin())
        {

            cout<<"Plugin cargado: "<<ruta_actual<<"\n";

        }else{

            cout<<"Plugin cargado: (ninguno)\n";

        }
        cout<<"1. Cargar archivo plugin (.dll)\n";
        cout<<"2. Inspeccionar funciones\n";
        cout<<"3. Ejecutar metodos\n";
        cout<<"4. Terminar programa\n";
        opcion=leer_linea("Ingrese una opcion: ");

        if(opcion=="1"){

            cargar_plugin();

        }else if(opcion=="2"){

            inspeccionar_plugin();

        }else if(opcion=="3"){

            ejecutar_metodos();

        }else if(opcion=="4"){

            liberar_plugin();
            cout<<"Hasta luego!\n";

        }else{

            cout<<"\nOpcion no valida\n";

        }

    }while(opcion!="4");

    return 0;
}