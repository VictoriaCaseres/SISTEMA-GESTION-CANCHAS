#include "Paletas.h"
#include "ArchivoPaletas.h"
#include <iostream>
#include <cstring>

using namespace std;

// Setters
void Paleta::setMarca(const char* m) {
    strncpy(marca, m, sizeof(marca));
    marca[sizeof(marca) - 1] = '\0';
}

void Paleta::setModelo(const char* m) {
    strncpy(modelo, m, sizeof(modelo));
    modelo[sizeof(modelo) - 1] = '\0';
}

void Paleta::setPrecioAlquiler(float p) {
    precioAlquiler = p;
}

void Paleta::setDisponible(bool d) {
    disponible = d;
}

void Paleta::setDisponibleAlquiler(bool d) {
    disponibleAlquiler = d;
}

// Getters
const char* Paleta::getMarca() {
    return marca;
}

const char* Paleta::getModelo() {
    return modelo;
}

float Paleta::getPrecioAlquiler() {
    return precioAlquiler;
}

bool Paleta::getDisponible() {
    return disponible;
}

bool Paleta::getDisponibleAlquiler() {
    return disponibleAlquiler;
}

// Método Cargar
bool Paleta::Cargar() {
    // ---- Limpiar buffer
    cin.ignore();
    disponibleAlquiler = false;

    ArchivoPaletas arc("paletas.dat");

    // ---- Pedir modelo hasta que no este repetido
    do {
        cout << "Ingrese modelo (ID): ";
        cin.getline(modelo, 30);

        if (arc.buscarPaleta(modelo) >= 0) {
            cout << "El modelo ingresado ya existe en el archivo. Intente nuevamente." << endl;
        } else {
            break; // modelo no repetido
        }
    } while (true);

    cout << "Ingrese marca: ";
    cin.getline(marca, 30);

    // ---- Validación del precio
    while (true) {
        cout << "Ingrese precio de alquiler por hora: $";
        cin >> precioAlquiler;

        if (cin.fail() || precioAlquiler < 0) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Precio inválido. Ingrese un número positivo." << endl;
        } else {
            break;
        }
    }

    // ---- Validación de disponibilidad
    while (true) {
        cout << "Esta disponible? (1 = si, 0 = no): ";
        cin >> disponible;

        if (cin.fail() || (disponible != 0 && disponible != 1)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Entrada inválida. Ingrese 1 (sí) o 0 (no)." << endl;
        } else {
            break;
        }
    }

    disponibleAlquiler = disponible;

    return true;
}


// Método Mostrar
void Paleta::Mostrar() {
    cout << "-------------------------------" << endl;
    cout << "Modelo (ID): " << modelo << endl;
    cout << "Marca: " << marca << endl;
    cout << "Precio Alquiler: $" << precioAlquiler << endl;
    cout << "Estado: " << (disponible ? "Disponible" : "No disponible") << endl;
    cout << "Estado Alquiler: " << (disponibleAlquiler ? "Disponible para alquiler" : "No disponible para alquiler") << endl;
    cout << "-------------------------------" << endl;
}
