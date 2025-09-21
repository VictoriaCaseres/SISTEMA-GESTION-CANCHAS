#include "AlquilerCancha.h"
#include "ArchivoCanchas.h"
#include "ArchivoCliente.h"
#include <iostream>
#include <cstring>

using namespace std;

// ---- Constructor por defecto que inicializa todos los atributos en cero o vacios
AlquilerCancha::AlquilerCancha() {
    numeroCancha = 0;
    dniCliente = 0;
    horas = 0;
    precioTotal = 0;
}

// ---- Metodo para cargar un nuevo alquiler de cancha
bool AlquilerCancha::Cargar(Cancha* listaCanchas, int cantidad) {
    // ---- Carga la fecha del alquiler
    fecha.Cargar();

    // ---- Solicita el DNI del cliente y valida que solo contenga numeros y tenga una longitud entre 7 y 9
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

    // ---- Convierte el string a entero
    dniCliente = stoi(dniStr);

    // ---- Verifica si el cliente existe en la base de datos
    ArchivoCliente archivoClientes;
    int posCliente = archivoClientes.Buscar(dniCliente);
    if (posCliente == -1) {
        std::cout << "El cliente con DNI " << dniCliente << " no existe en la base de datos.\n";
        std::cout << "Primero debe registrarlo antes de continuar con el alquiler.\n";
        return false;
    }

    // ---- Solicita la duracion del alquiler en horas (1 o 2)
    std::cout << "Duracion del alquiler:\n";
    std::cout << "1. 1 hora\n2. 2 horas\nSeleccione opcion: ";
    int opcion;
    std::cin >> opcion;

    while (opcion != 1 && opcion != 2) {
        std::cout << "Opcion invalida. Ingrese 1 o 2: ";
        std::cin >> opcion;
    }

    // ---- Guarda la cantidad de horas seleccionadas
    horas = opcion;

    // ---- Muestra la lista de canchas disponibles para alquilar
    std::cout << "\nCANCHAS DISPONIBLES:\n";
    int disponibles = 0;
    int opcionNumero = 1;
    for (int i = 0; i < cantidad; ++i) {
        if (listaCanchas[i].getDisponible() && listaCanchas[i].getDisponibleAlquiler()) {
            std::cout << opcionNumero << ") ";
            listaCanchas[i].Mostrar();
            opcionNumero++;
            disponibles++;
        }
    }

    // ---- Si no hay ninguna cancha disponible, se cancela el proceso
    if (disponibles == 0) {
        std::cout << "No hay canchas disponibles.\n";
        return false;
    }

    // ---- Solicita al usuario que seleccione una cancha de la lista
    int seleccion;
    std::cout << "Seleccione el numero de la cancha a alquilar (posicion en lista): ";
    std::cin >> seleccion;

    // ---- Valida que la seleccion sea correcta y que la cancha este disponible
    while (seleccion < 1 || seleccion > cantidad ||
          !listaCanchas[seleccion - 1].getDisponible() ||
          !listaCanchas[seleccion - 1].getDisponibleAlquiler()) {
        std::cout << "Opcion invalida. Intente nuevamente: ";
        std::cin >> seleccion;
    }

    // ---- Marca la cancha como no disponible para alquiler
    Cancha& canchaElegida = listaCanchas[seleccion - 1];
    canchaElegida.setDisponibleAlquiler(false);

    // ---- Actualiza el archivo de canchas con la disponibilidad modificada
    ArchivoCanchas archivo;
    int pos = archivo.buscarCancha(canchaElegida.getNumeroCancha());
    if (pos >= 0) {
        archivo.modificarRegistro(canchaElegida, pos);
    } else {
        std::cout << "Error: No se pudo actualizar la cancha.\n";
    }

    // ---- Registra los datos del alquiler
    numeroCancha = canchaElegida.getNumeroCancha();
    precioTotal = canchaElegida.getPrecioHora() * horas;

    // ---- Muestra un resumen del alquiler realizado
    std::cout << "\n----------------------------------------\n";
    std::cout << "Cancha Nro '" << numeroCancha << "' registrada al alquiler.\n";
    std::cout << "Total a pagar: $" << precioTotal << "\n";
    std::cout << "----------------------------------------\n";

    return true;
}

// ---- Metodo para mostrar los detalles del alquiler
void AlquilerCancha::Mostrar() {
    cout << "\n--- DETALLES DEL ALQUILER DE CANCHA ---\n";
    cout << "DNI del cliente: " << dniCliente << endl;
    cout << "Fecha: " << fecha.toString() << endl;
    cout << "Nro Cancha: " << numeroCancha << endl;
    cout << "Duracion: " << horas << " hora(s)" << endl;
    cout << "Precio total: $" << precioTotal << endl;
}

// ---- Getter que devuelve el numero de cancha
int AlquilerCancha::getNumeroCancha() { return numeroCancha; }

// ---- Getter que devuelve el DNI del cliente
int AlquilerCancha::getDniCliente() { return dniCliente; }

// ---- Getter que devuelve la cantidad de horas alquiladas
int AlquilerCancha::getHoras() { return horas; }

// ---- Getter que devuelve el precio total del alquiler
float AlquilerCancha::getPrecioTotal() { return precioTotal; }

// ---- Getter que devuelve la fecha del alquiler
Fecha AlquilerCancha::getFecha() { return fecha; }
