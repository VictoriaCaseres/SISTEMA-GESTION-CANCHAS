#include<iostream>
#include<cstring>
#include "FuncionesMenuCanchas.h"
#include "MenuCanchas.h"

using namespace std;

int menuCanchas(){
    int opcion;
    while(true){
        system("cls");
        cout << "****** MENU CANCHAS ******" << endl;
        cout << "1. AGREGAR CANCHA" << endl;
        cout << "2. DAR DE BAJA UNA CANCHA" << endl;
        cout << "3. REACTIVAR UNA CANCHA" << endl;
        cout << "4. MODIFICAR PRECIO POR HORA" << endl;
        cout << "5. LISTAR CANCHAS DISPONIBLES" << endl;
        cout << "0. REGRESAR AL MENU PRINCIPAL" << endl;
        cout << "****************************" << endl;
        cout << "SELECCIONAR OPCION: ";
        cin >> opcion;
        system("cls");

        switch(opcion){
            case 1:
                agregarCancha();
                break;
            case 2:
                bajaCancha();
                break;
            case 3:
                reactivarCancha();
                break;
            case 4:
                modificarPrecioHora();
                break;
            case 5:
                listarCanchas();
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
