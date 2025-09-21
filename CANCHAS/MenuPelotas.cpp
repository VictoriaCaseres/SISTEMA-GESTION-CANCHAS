#include <iostream>
#include "FuncionesMenuPelotas.h"
using namespace std;


int menuPelotas(){
    int opcion;
    while(true){
        system("cls");
        cout << "****** MENU PELOTAS ******" << endl;
        cout << "1. AGREGAR PELOTA" << endl;
        cout << "2. DAR DE BAJA UNA PELOTA" << endl;
        cout << "3. REACTIVAR UNA PELOTA" << endl;
        cout << "4. MODIFICAR PRECIO POR HORA" << endl;
        cout << "5. LISTAR PELOTAS DISPONIBLES" << endl;
        cout << "0. REGRESAR AL MENU PRINCIPAL" << endl;
        cout << "****************************" << endl;
        cout << "SELECCIONAR OPCION: ";
        cin >> opcion;
        system("cls");

        switch(opcion){
            case 1:
                agregarPelota();
                break;
            case 2:
                bajaPelota();
                break;
            case 3:
                reactivarPelota();
                break;
            case 4:
                modificarPrecioAlquilerPelota();
                break;
            case 5:
                listarPelotas();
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
