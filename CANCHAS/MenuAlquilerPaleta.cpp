#include <iostream>
#include <cstdlib>
#include "FuncionesMenuAlquilerPaleta.h"

using namespace std;

int menuAlquilerPaletas() {
    int opcion;

    while (true) {
        system("cls");
        cout << "****** MENU ALQUILER PALETAS ******" << endl;
        cout << "1. REGISTRAR NUEVO ALQUILER" << endl;
        cout << "2. LIBERAR PALETA" << std::endl;
        cout << "3. LISTAR TODOS LOS ALQUILERES" << endl;
        cout << "0. REGRESAR AL MENU PRINCIPAL" << endl;
        cout << "***********************************" << endl;
        cout << "SELECCIONAR OPCION: ";
        cin >> opcion;
        system("cls");
        switch (opcion) {
            case 1:
                registrarAlquilerPaleta();
                break;
            case 2:
                liberarPaleta();
                break;
            case 3:
                listarAlquileresPaleta();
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
