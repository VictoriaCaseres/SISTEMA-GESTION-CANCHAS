#include <iostream>
#include <cstdlib>
#include <cstring>

#include "FuncionesMenuPaletas.h"

using namespace std;

int menuPaletas(){
    int opcion;
    while(true){
        system("cls");
        cout << "****** MENU PALETAS ******" << endl;
        cout << "1. AGREGAR PALETA" << endl;
        cout << "2. DAR DE BAJA UNA PALETA" << endl;
        cout << "3. REACTIVAR UNA PALETA" << endl;
        cout << "4. MODIFICAR PRECIO POR HORA" << endl;
        cout << "5. LISTAR PALETAS" << endl;
        cout << "0. REGRESAR AL MENU PRINCIPAL" << endl;
        cout << "****************************" << endl;
        cout << "SELECCIONAR OPCION: ";
        cin >> opcion;
        system("cls");

        switch(opcion){
            case 1:
                agregarPaleta();
                break;
            case 2:
                bajaPaleta();
                break;
            case 3:
                reactivarPaleta();
                break;
            case 4:
                modificarPrecioAlquiler();
                break;
            case 5:
                listarPaletas();
                break;
            case 0:
                return 0;
            default:
                cout << "LA SELECCION NO ES CORRECTA" << endl;
        }
        system("pause");
    }
    return 0;
}
