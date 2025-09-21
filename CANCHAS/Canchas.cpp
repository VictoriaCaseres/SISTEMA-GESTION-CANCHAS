#include <iostream>
#include <cstdlib>
#include <cstring>

#include "Canchas.h"

// ---- Setters

// Establece el número de cancha
void Cancha::setNumeroCancha(int num) {
    numeroCancha = num;
}

// Establece el tipo de cancha, solo 1 o 2 son válidos, sino se marca como inválido (0)
void Cancha::setTipo(int t) {
    if (t == 1 || t == 2) {
        tipo = t;
    } else {
        tipo = 0; // inválido
    }
}

// Establece si la cancha está disponible o no
void Cancha::setDisponible(bool disp) {
    disponible = disp;
}

// Establece el precio por hora de la cancha
void Cancha::setPrecioHora(float precio) {
    precioHora = precio;
}

// Establece si la cancha está disponible para alquiler
void Cancha::setDisponibleAlquiler(bool d) {
    disponibleAlquiler = d;
}

// ---- Getters

// Obtiene el número de cancha
int Cancha::getNumeroCancha() {
    return numeroCancha;
}

// Obtiene el tipo de cancha
int Cancha::getTipo() {
    return tipo;
}

// Obtiene el estado de disponibilidad de la cancha
bool Cancha::getDisponible() {
    return disponible;
}

// Obtiene el precio por hora de la cancha
float Cancha::getPrecioHora() {
    return precioHora;
}

// Obtiene el estado de disponibilidad para alquiler
bool Cancha::getDisponibleAlquiler() {
    return disponibleAlquiler;
}

// ---- Método para cargar datos de la cancha desde la entrada estándar o con número dado

bool Cancha::Cargar(int _num) {
    // Si se pasa un número distinto de 0, se valida y asigna directamente
    if (_num != 0) {
        if (_num >= 1 && _num <= 15) {
            numeroCancha = _num;
            cout << "Numero de cancha: " << numeroCancha << endl;
        } else {
            cout << "Numero de cancha invalido. Debe estar entre 1 y 15." << endl;
            return false;
        }
    } else {
        // Si no se pasa número, se solicita al usuario y se valida la entrada
        while (true) {
            cout << "Ingrese numero de cancha (1 a 15): ";
            cin >> numeroCancha;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Entrada invalida. Debe ingresar un numero entre 1 y 15." << endl;
                continue;
            }

            if (numeroCancha < 1 || numeroCancha > 15) {
                cout << "Numero de cancha invalido. Intente nuevamente." << endl;
                continue;
            }

            break;
        }
    }

    // Solicitar y validar tipo de cancha (1 o 2)
    while (true) {
        cout << "Ingrese tipo de cancha (1-Futbol, 2-Padel): ";
        cin >> tipo;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Entrada invalida. Solo se permite 1 o 2." << endl;
            continue;
        }

        if (tipo != 1 && tipo != 2) {
            cout << "Tipo invalido. Solo se permite 1 (Futbol) o 2 (Padel)." << endl;
            continue;
        }

        break;
    }

    // Solicitar y validar precio por hora (>0)
    while (true) {
        cout << "Ingrese precio por hora: ";
        cin >> precioHora;

        if (cin.fail() || precioHora <= 0) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Precio invalido. Debe ser un numero mayor a 0." << endl;
            continue;
        }

        break;
    }

    // Solicitar y validar disponibilidad (1 o 0)
    while (true) {
        cout << "¿Esta disponible? (1 = si, 0 = no): ";
        cin >> disponible;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Entrada invalida. Ingrese 1 (si) o 0 (no)." << endl;
            continue;
        }

        if (disponible != 0 && disponible != 1) {
            cout << "Valor invalido. Solo se permite 1 o 0." << endl;
            continue;
        }

        break;
    }

    // Inicializamos el estado de disponibilidad para alquiler igual que la disponibilidad general
    disponibleAlquiler = disponible;

    return true;
}

// ---- Método para mostrar los datos de la cancha
void Cancha::Mostrar() {
    cout << "-----------------------------------" << endl;
    cout << "Nro Cancha: " << numeroCancha << endl;
    cout << "Tipo: " << (tipo == 1 ? "Futbol" : "Padel") << endl;
    cout << "Precio por hora: $" << precioHora << endl;
    cout << "Estado: " << (disponible ? "Disponible" : "No disponible") << endl;
    cout << "Estado Alquiler: " << (disponibleAlquiler ? "Disponible para alquiler" : "No disponible para alquiler") << endl;
    cout << "-----------------------------------" << endl;
}
