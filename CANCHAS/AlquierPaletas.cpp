#include "AlquilerPaletas.h"
#include "ArchivoPaletas.h"
#include "ArchivoCliente.h"
#include <iostream>
#include <cstring>

using namespace std;

// ---- Constructor por defecto, inicializa los atributos con valores neutros
AlquilerPaleta::AlquilerPaleta() {
    _horasAlquiler = 0;
    _dniCliente = 0;
    _modeloPaleta[0] = '\0';
    _precioTotal = 0;
}

// ---- Metodo para cargar un nuevo alquiler de paleta
bool AlquilerPaleta::Cargar(Paleta* listaPaletas, int cantidad) {
    // ---- Cargar la fecha del alquiler
    _fechaAlquiler.Cargar();

    // ---- Solicita el DNI del cliente, validando que sea numerico y tenga la longitud correcta
    std::string dniStr;
    bool dniValido = false;

    while (!dniValido) {
        std::cout << "Ingrese el DNI del cliente (solo numeros): ";
        std::cin >> dniStr;

        dniValido = true;
        for (char c : dniStr) {
            if (!isdigit(c)) {
                dniValido = false;
                break;
            }
        }

        if (!dniValido || dniStr.length() < 7 || dniStr.length() > 9) {
            std::cout << "DNI invalido. Debe contener solo numeros y tener entre 7 y 9 digitos.\n";
            dniValido = false;
        }
    }

    // ---- Convierte el string a entero una vez validado
    _dniCliente = stoi(dniStr);

    // ---- Verifica si el cliente existe en el archivo
    ArchivoCliente archivoClientes;
    int posCliente = archivoClientes.Buscar(_dniCliente);
    if (posCliente == -1) {
        std::cout << "El cliente con DNI " << _dniCliente << " no existe en la base de datos.\n";
        std::cout << "Primero debe registrarlo antes de continuar con el alquiler.\n";
        return false;
    }

    // ---- Solicita la duracion del alquiler (1 o 2 horas)
    std::cout << "Duracion del alquiler:\n";
    std::cout << "1. 1 hora\n2. 2 horas\nSeleccione opcion: ";
    int opcion;
    std::cin >> opcion;

    while (opcion != 1 && opcion != 2) {
        std::cout << "Opcion invalida. Ingrese 1 o 2: ";
        std::cin >> opcion;
    }

    _horasAlquiler = opcion;

    // ---- Muestra las paletas disponibles para alquilar
    std::cout << "\nPALETAS DISPONIBLES:\n";
    int disponibles = 0;
    int opcionNumero = 1;
    for (int i = 0; i < cantidad; ++i) {
        if (listaPaletas[i].getDisponible() && listaPaletas[i].getDisponibleAlquiler()) {
            std::cout << opcionNumero << ") ";
            listaPaletas[i].Mostrar();
            disponibles++;
            opcionNumero++;
        }
    }

    // ---- Si no hay ninguna paleta disponible, finaliza el proceso
    if (disponibles == 0) {
        std::cout << "No hay paletas disponibles.\n";
        return false;
    }

    // ---- Permite seleccionar una paleta disponible para alquilar
    int seleccion;
    std::cout << "Seleccione el numero de la paleta a alquilar: ";
    std::cin >> seleccion;

    // ---- Valida que la opcion seleccionada sea valida y que la paleta este disponible
    while (seleccion < 1 || seleccion > cantidad ||
           !listaPaletas[seleccion - 1].getDisponible() ||
           !listaPaletas[seleccion - 1].getDisponibleAlquiler()) {
        std::cout << "Opcion invalida. Intente nuevamente: ";
        std::cin >> seleccion;
    }

    // ---- Marca la paleta seleccionada como no disponible para alquiler
    Paleta& paletaElegida = listaPaletas[seleccion - 1];
    paletaElegida.setDisponibleAlquiler(false);

    // ---- Actualiza el archivo de paletas para reflejar el cambio en la disponibilidad
    ArchivoPaletas archi;
    int pos = archi.buscarPaleta(paletaElegida.getModelo());
    if (pos >= 0) {
        archi.modificarRegistro(paletaElegida, pos);
    } else {
        std::cout << "Error: No se pudo actualizar el archivo de paletas.\n";
    }

    // ---- Registra los datos del alquiler
    strcpy(_modeloPaleta, paletaElegida.getModelo());
    _precioTotal = paletaElegida.getPrecioAlquiler() * _horasAlquiler;

    // ---- Muestra resumen del alquiler
    std::cout << "\n----------------------------------------\n";
    std::cout << "Paleta modelo '" << _modeloPaleta << "' registrada al alquiler.\n";
    std::cout << "Total a pagar por el alquiler: $" << _precioTotal << "\n";
    std::cout << "----------------------------------------\n";

    return true;
}

// ---- Metodo para mostrar los datos de un alquiler registrado
void AlquilerPaleta::Mostrar() {
    cout << "\n--- DETALLES DEL ALQUILER DE PALETA ---\n";
    cout << "DNI del cliente: " << _dniCliente << endl;
    cout << "Fecha: " << _fechaAlquiler.toString() << endl;
    cout << "Duracion: " << _horasAlquiler << " hora(s)" << endl;
    cout << "Modelo de paleta: " << _modeloPaleta << endl;
    cout << "Precio total: $" << _precioTotal << endl;
}

// ---- Getter para obtener la fecha del alquiler
Fecha AlquilerPaleta::getFecha() { return _fechaAlquiler; }

// ---- Getter para obtener la duracion del alquiler
int AlquilerPaleta::getHorasAlquiler() { return _horasAlquiler; }

// ---- Getter para obtener el DNI del cliente
int AlquilerPaleta::getDniCliente() { return _dniCliente; }

// ---- Getter para obtener el modelo de la paleta alquilada
const char* AlquilerPaleta::getModeloPaleta() { return _modeloPaleta; }

// ---- Getter para obtener el precio total del alquiler
float AlquilerPaleta::getPrecioTotal() { return _precioTotal; }
