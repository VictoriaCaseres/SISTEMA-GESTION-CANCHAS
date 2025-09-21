#include <iostream>
#include <cstdlib>
#include "Pelotas.h"
#include "ArchivoPelotas.h"

using namespace std;

// Setters
void Pelotas::setMarca(const char* m) {
    strncpy(marca, m, sizeof(marca));
    marca[sizeof(marca) - 1] = '\0';
}

void Pelotas::setModelo(const char* m) {
    strncpy(modelo, m, sizeof(modelo));
    modelo[sizeof(modelo) - 1] = '\0';
}

void Pelotas::setPrecioAlquiler(float p) {
    precioAlquiler = p;
}

void Pelotas::setDisponible(bool d) {
    disponible = d;
}

void Pelotas::setDisponibleAlquiler(bool d) {
    disponibleAlquiler = d;
}

// Getters
const char* Pelotas::getMarca() {
    return marca;
}

const char* Pelotas::getModelo() {
    return modelo;
}

float Pelotas::getPrecioAlquiler() {
    return precioAlquiler;
}

bool Pelotas::getDisponible() {
    return disponible;
}

bool Pelotas::getDisponibleAlquiler() {
    return disponibleAlquiler;
}

// ---- Metodo Cargar
bool Pelotas::Cargar() {
    cin.ignore(); // limpiar buffer
    disponibleAlquiler = false;

    ArchivoPelotas arc("pelotas.dat");

    // ---- Validar existencia de modelo duplicado
    do {
        cout << "Ingrese modelo (ID): ";
        cin.getline(modelo, 30);

        if (arc.buscarPelotas(modelo) >= 0) {
            cout << "El modelo ingresado ya existe en el archivo. Intente con otro." << endl;
        } else {
            break;
        }
    } while (true);

    cout << "Ingrese marca: ";
    cin.getline(marca, 30);

    // ---- Validar precio de alquiler
    do {
        cout << "Ingrese precio de alquiler por hora: $";
        cin >> precioAlquiler;

        if (cin.fail() || precioAlquiler <= 0) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Precio invalido. Debe ser un numero mayor que 0." << endl;
            // ---- Forzar repeticion del bucle hasta q ingrese un valor correcto
            precioAlquiler = -1;
        }
    } while (precioAlquiler <= 0);

    // ---- Validar disponibilidad
    bool entradaValida = false;
    while (!entradaValida) {
        cout << "Esta disponible? (1 = si, 0 = no): ";
        cin >> disponible;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Entrada inválida. Debe ingresar 1 o 0." << endl;
        } else if (disponible != 0 && disponible != 1) {
            cout << "Opción inválida. Solo se permite 1 (sí) o 0 (no)." << endl;
        } else {
            entradaValida = true;
        }
    }

    disponibleAlquiler = disponible;
    return true;
}




// Método Mostrar
void Pelotas::Mostrar() {
    cout << "-------------------------------" << endl;
    cout << "Modelo (ID): " << modelo << endl;
    cout << "Marca: " << marca << endl;
    cout << "Precio Alquiler: $" << precioAlquiler << endl;
    cout << "Estado: " << (disponible ? "Disponible" : "No disponible") << endl;
    cout << "Estado Alquiler: " << (disponibleAlquiler ? "Disponible para alquiler" : "No disponible para alquiler") << endl;
    cout << "-------------------------------" << endl;
}
