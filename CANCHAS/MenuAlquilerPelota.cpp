#include <iostream>
#include <cstdlib>
#include "FuncionesMenuAlquilerPelota.h"

using namespace std;

int menuAlquilerPelotas() {
    int opcion;

    while (true) {
        system("cls");
        cout << "****** MENU ALQUILER PELOTAS ******" << endl;
        cout << "1. REGISTRAR NUEVO ALQUILER" << endl;
        cout << "2. LIBERAR PELOTA" << endl;
        cout << "3. LISTAR TODOS LOS ALQUILERES" << endl;
        cout << "0. REGRESAR AL MENU PRINCIPAL" << endl;
        cout << "***********************************" << endl;
        cout << "SELECCIONAR OPCION: ";
        cin >> opcion;
        system("cls");

        switch (opcion) {
            case 1:
                registrarAlquilerPelota();
                break;
            case 2:
                liberarPelota();
                break;
            case 3:
                listarAlquileresPelota();
                break;
            case 0:
                return 0;
            default:
                cout << "OPCION INVALIDA." << endl;
        }
        system("pause");
        system("cls");
    }
}
