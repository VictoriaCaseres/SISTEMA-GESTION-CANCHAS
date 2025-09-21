#include "AlquilerPelota.h"
#include "ArchivoPelotas.h"
#include "ArchivoCliente.h"
#include <iostream>
#include <cstring>

using namespace std;

// ---- Constructor por defecto que inicializa todos los atributos del alquiler
AlquilerPelota::AlquilerPelota() {
    _horasAlquiler = 0;
    _dniCliente = 0;
    _modeloPelota[0] = '\0';
    _precioTotal = 0;
}

// ---- Metodo que permite cargar un nuevo alquiler de pelota
bool AlquilerPelota::Cargar(Pelotas* listaPelotas, int cantidad) {
    // ---- Se carga la fecha del alquiler
    _fechaAlquiler.Cargar();

    // ---- Se solicita y valida el DNI del cliente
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

    // ---- Se convierte el DNI a entero
    _dniCliente = stoi(dniStr);

    // ---- Se verifica si el cliente existe en el archivo de clientes
    ArchivoCliente archivoClientes;
    int posCliente = archivoClientes.Buscar(_dniCliente);
    if (posCliente == -1) {
        std::cout << "El cliente con DNI " << _dniCliente << " no existe en la base de datos.\n";
        std::cout << "Primero debe registrarlo antes de continuar con el alquiler.\n";
        return false;
    }

    // ---- Se elige la duracion del alquiler (1 o 2 horas)
    std::cout << "Duracion del alquiler:\n";
    std::cout << "1. 1 hora\n2. 2 horas\nSeleccione opcion: ";
    int opcion;
    std::cin >> opcion;

    while (opcion != 1 && opcion != 2) {
        std::cout << "Opcion invalida. Ingrese 1 o 2: ";
        std::cin >> opcion;
    }

    _horasAlquiler = opcion;

    // ---- Se listan las pelotas disponibles para alquilar
    std::cout << "\nPELOTAS DISPONIBLES:\n";
    int disponibles = 0;
    int opcionNumero = 1;
    for (int i = 0; i < cantidad; ++i) {
        if (listaPelotas[i].getDisponible() && listaPelotas[i].getDisponibleAlquiler()) {
            std::cout << opcionNumero << ") ";
            listaPelotas[i].Mostrar();
            disponibles++;
            opcionNumero++;
        }
    }

    // ---- Si no hay pelotas disponibles, se cancela el alquiler
    if (disponibles == 0) {
        std::cout << "No hay pelotas disponibles.\n";
        return false;
    }

    // ---- Se solicita la seleccion de la pelota a alquilar
    int seleccion;
    std::cout << "Seleccione el numero de la pelota a alquilar: ";
    std::cin >> seleccion;

    // ---- Se valida que la pelota seleccionada sea valida y este disponible
    while (seleccion < 1 || seleccion > cantidad ||
           !listaPelotas[seleccion - 1].getDisponible() ||
           !listaPelotas[seleccion - 1].getDisponibleAlquiler()) {
        std::cout << "Opcion invalida. Intente nuevamente: ";
        std::cin >> seleccion;
    }

    // ---- Se realiza la baja logica para indicar que la pelota esta alquilada
    Pelotas& pelotaElegida = listaPelotas[seleccion - 1];
    pelotaElegida.setDisponibleAlquiler(false);

    // ---- Se actualiza el archivo de pelotas con la modificacion
    ArchivoPelotas archi;
    int pos = archi.buscarPelotas(pelotaElegida.getModelo());
    if (pos >= 0) {
        archi.modificarRegistro(pelotaElegida, pos);
    } else {
        std::cout << "Error: No se pudo actualizar el archivo de pelotas.\n";
    }

    // ---- Se guarda el modelo y se calcula el precio total del alquiler
    strcpy(_modeloPelota, pelotaElegida.getModelo());
    _precioTotal = pelotaElegida.getPrecioAlquiler() * _horasAlquiler;

    // ---- Se muestra un resumen del alquiler
    std::cout << "\n----------------------------------------\n";
    std::cout << "Pelota modelo '" << _modeloPelota << "' registrada al alquiler.\n";
    std::cout << "Total a pagar por el alquiler: $" << _precioTotal << "\n";
    std::cout << "----------------------------------------\n";

    return true;
}

// ---- Metodo que muestra los datos del alquiler realizado
void AlquilerPelota::Mostrar() {
    cout << "\n--- DETALLES DEL ALQUILER DE PELOTA ---\n";
    cout << "DNI del cliente: " << _dniCliente << endl;
    cout << "Fecha: " << _fechaAlquiler.toString() << endl;
    cout << "Duracion: " << _horasAlquiler << " hora(s)" << endl;
    cout << "Modelo de pelota: " << _modeloPelota << endl;
    cout << "Precio total: $" << _precioTotal << endl;
}

// ---- Getter que devuelve la fecha del alquiler
Fecha AlquilerPelota::getFecha() { return _fechaAlquiler; }

// ---- Getter que devuelve la cantidad de horas del alquiler
int AlquilerPelota::getHorasAlquiler() { return _horasAlquiler; }

// ---- Getter que devuelve el DNI del cliente
int AlquilerPelota::getDniCliente() { return _dniCliente; }

// ---- Getter que devuelve el modelo de la pelota
const char* AlquilerPelota::getModeloPelota() { return _modeloPelota; }

// ---- Getter que devuelve el precio total del alquiler
float AlquilerPelota::getPrecioTotal() { return _precioTotal; }
