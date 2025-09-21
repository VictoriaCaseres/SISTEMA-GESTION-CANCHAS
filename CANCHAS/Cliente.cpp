#include "Cliente.h"
#include "ArchivoCliente.h"
#include <iostream>
#include <cstring>
#include <limits>

using namespace std;

Cliente::Cliente() {
    _idCliente = 0;
    _telefono = 0;
    strcpy(_nombre, "");
    strcpy(_apellido, "");
    strcpy(_email, "");
    _estado = true;
}

Cliente::Cliente(int idCliente, const char* nombre, const char* apellido, int telefono, const char* email, bool estado) {
    _idCliente = idCliente;
    strncpy(_nombre, nombre, 20);
    _nombre[20 - 1] = '\0';
    strncpy(_apellido, apellido, 20);
    _apellido[20 - 1] = '\0';
    _telefono = telefono;
    strncpy(_email, email, 50);
    _email[50 - 1] = '\0';
    _estado = estado;
}

bool Cliente::cargarCliente() {
    ArchivoCliente arc("clientes.dat");

    // --- Pedir DNI hasta que no esté repetido
    do {
        cout << "Ingrese DNI del Cliente: ";
        cin >> _idCliente;
        cin.ignore();

        if (arc.Buscar(_idCliente) >= 0) {
            cout << "El DNI del cliente ingresado ya existe en el archivo. Intente con otro." << endl;
        } else {
            break;
        }
    } while (true);

    cout << "Ingrese Nombre del Cliente: ";
    cin.getline(_nombre, 20);
    while (strlen(_nombre) == 0) {
        cout << "El nombre no puede estar vacío. Ingrese Nombre del Cliente: ";
        cin.getline(_nombre, 20);
    }

    cout << "Ingrese Apellido del Cliente: ";
    cin.getline(_apellido, 20);
    while (strlen(_apellido) == 0) {
        cout << "El apellido no puede estar vacío. Ingrese Apellido del Cliente: ";
        cin.getline(_apellido, 20);
    }

    while (true) {
        cout << "Ingrese Telefono del Cliente: ";
        cin >> _telefono;
        if (cin.fail() || _telefono <= 0) {
            cout << "Telefono inválido. Ingrese un numero válido." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            cin.ignore();
            break;
        }
    }

    cout << "Ingrese Email del Cliente: ";
    cin.getline(_email, 50);
    while (strlen(_email) == 0) {
        cout << "El email no puede estar vacío. Ingrese Email del Cliente: ";
        cin.getline(_email, 50);
    }

    _estado = true;
    return true;
}


void Cliente::mostrarCliente() {
    cout << "ID: " << _idCliente << endl;
    cout << "Nombre: " << _nombre << " " << _apellido << endl;
    cout << "Telefono: " << _telefono << endl;
    cout << "Email: " << _email << endl;
    cout << "Estado: " << (_estado ? "Activo" : "Inactivo") << endl;
}

// Setters
void Cliente::setIdCliente(int idCliente) { _idCliente = idCliente; }
void Cliente::setNombre(const char* nombre) {
    strncpy(_nombre, nombre, 20);
    _nombre[20 - 1] = '\0';
}
void Cliente::setApellido(const char* apellido) {
    strncpy(_apellido, apellido, 20);
    _apellido[20 - 1] = '\0';
}
void Cliente::setTelefono(int telefono) { _telefono = telefono; }
void Cliente::setEmail(const char* email) {
    strncpy(_email, email, 50);
    _email[50 - 1] = '\0';
}
void Cliente::setEstado(bool estado) { _estado = estado; }

// Getters
int Cliente::getIdCliente() { return _idCliente; }
const char* Cliente::getNombre() { return _nombre; }
const char* Cliente::getApellido() { return _apellido; }
int Cliente::getTelefono() { return _telefono; }
const char* Cliente::getEmail() { return _email; }
bool Cliente::getEstado() { return _estado; }
