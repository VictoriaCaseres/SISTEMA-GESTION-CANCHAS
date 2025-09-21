#include <iostream>
#include <cstdlib>

#include "MenuCanchas.h"
#include "MenuAlquilerPaleta.h"
#include "ArchivoCanchas.h"
#include "MenuPaletas.h"
#include "MenuPelotas.h"
#include "MenuClientes.h"
#include "MenuAlquilerCancha.h"
#include "MenuAlquilerPelota.h"


using namespace std;

int main() {
    int opcion;

    while (true) {
        system("cls");
        cout << "==============================================" << endl;
        cout << "  Bienvenidos al SISTEMA GESTOR DE CANCHAS" << endl;
        cout << "         DE PADEL Y FUTBOL" << endl;
        cout << "==============================================" << endl;
        cout << "1. ALQUILER DE CANCHA" << endl;
        cout << "2. ALQUILER DE PALETA" << endl;
        cout << "3. ALQUILER DE PELOTA" << endl;
        cout << "4. GESTION DE CANCHAS" << endl;
        cout << "5. GESTION DE PALETAS" << endl;
        cout << "6. GESTION DE PELOTAS" << endl;
        cout << "7. GESTION DE CLIENTES" << endl;
        cout << "0. SALIR" << endl;
        cout << "----------------------------------------------" << endl;
        cout << "Seleccione una opcion (0-7): ";
        cin >> opcion;

        system("cls");

        switch (opcion) {
            case 1:
                menuAlquilerCanchas();
                break;
            case 2:
                menuAlquilerPaletas();
                break;
            case 3:
                menuAlquilerPelotas();
                break;
            case 4:
                menuCanchas();
                break;
            case 5:
                menuPaletas();
                break;
            case 6:
                menuPelotas();
                break;
            case 7:
                menuClientes();
                break;
            case 0:
                return 0;
            default:
                cout << "LA SELECCION NO ES CORRECTA" << endl;
        }

    }

    return 0;
}

