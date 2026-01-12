#include "arbol_eventos.h"
#include <iostream>

using namespace std;

int main() {
    ArbolEventos arbol;
    int op;

    do{
        cout << "\n--- MENU EVENTOS ---\n"
             << "1. Cargar desde fichero\n"
             << "2. Insertar evento\n"
             << "3. Borrar evento\n"
             << "4. Listar cronologicamente\n"
             << "5. Contar eventos\n"
             << "6. Comprobar invariante\n"
             << "0. Salir\n> ";
        cin >> op; cin.ignore();

        if (op==1){
            cout << "Cargando eventos desde ficheros...\n";
            arbol.vaciar();
            bool ok = arbol.cargarFichero("datos/eventos.txt");
            cout << "CARGAR FICHERO: " << (ok ? "OK" : "ERROR") << "\n";
        } else if (op==2){
            int d,m,y; string t;
            cout <<"Introduce la fecha del nuevo evento (d, m, y): ";
            cin >> d >> m >> y; cin.ignore();
            cout << "Introduce la descripcion del evento: ";
            getline(cin,t);
            arbol.insertar(Evento(Fecha(d,m,y), t));
            cout << "OK";
        } else if (op==3){
            int d, m, y; string t;
            cout << "Introduce la fecha del evento a borrar (d, m, y): ";
            cin >> d>> m >> y; cin.ignore();
            cout << "Introduce la descripción del evento a borrar: ";
            getline(cin,t);
            cout<<(arbol.borrarEvento(Fecha(d,m,y),t)?"OK":"ERROR")<<"\n";
        } else if (op==4){
             auto lista = arbol.listarInorden();
            if(lista.empty()){
                cout << "Sin eventos\n";
            } else{
                for(auto &e : lista){
                    cout << e.obtenerFecha() << " - " << e.obtenerTexto() << "\n";
                }
            }
        } else if(op==5){
            cout << "Total eventos: " << arbol.contarEventos() << "\n";
        } else if(op==6){
            cout<<(arbol.invarianteCorrecto()?"OK":"ERROR")<<"\n";
        }
    } while (op!=0);
}