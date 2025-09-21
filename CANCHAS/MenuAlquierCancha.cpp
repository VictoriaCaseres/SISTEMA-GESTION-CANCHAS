#include <iostream>
#include <cstdlib>
#include "FuncionesMenuAlquilerCancha.h"

using namespace std;

int menuAlquilerCanchas() {
    int opcion;

    while (true) {
        system("cls");
        std::cout << "****** MENU ALQUILER CANCHAS ******" << std::endl;
        std::cout << "1. REGISTRAR NUEVO ALQUILER" << std::endl;
        std::cout << "2. LIBERAR CANCHA" << std::endl;
        std::cout << "3. LISTAR TODOS LOS ALQUILERES" << std::endl;
        std::cout << "4. BUSCAR ALQUILERES POR CLIENTE" << std::endl;
        std::cout << "5. REPORTE DE CANCHA MAS ALQUILADA POR MES" << std::endl;
        std::cout << "6. REPORTE DE CANCHA MAS ALQUILADA HISTORICO" << std::endl;
        std::cout << "7. REPORTE DE CANCHA MAS ALQUILADA POR DIA" << std::endl;
        std::cout << "0. REGRESAR AL MENU PRINCIPAL" << std::endl;
        std::cout << "***********************************" << std::endl;
        std::cout << "SELECCIONAR OPCION: ";
        std::cin >> opcion;
        system("cls");

        switch (opcion) {
            case 1:
                registrarAlquilerCancha();
                break;
            case 2:
                liberarCancha();
                break;
            case 3:
                listarAlquileresCancha();
                break;
            case 4:
                listarAlquileresPorCliente();
                break;
            case 5:
                canchaMasAlquiladaPorMes();
                break;
            case 6:
                canchaMasAlquiladaHistorico();
                break;
            case 7:
                canchaMasAlquiladaPorDia();
                break;
            case 0:
                return 0;
            default:
                std::cout << "OPCION INVALIDA." << std::endl;
        }

        system("pause");
        system("cls");
    }

}

