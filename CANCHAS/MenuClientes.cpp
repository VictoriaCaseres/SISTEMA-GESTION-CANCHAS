#include <iostream>
#include <locale.h>
#include <limits>
#include <cstring>  // para strcpy
#include "MenuClientes.h"
#include "Cliente.h"
#include "ArchivoCliente.h"

void limpiarBuffer() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void agregarCliente(ArchivoCliente& archivo) {
    Cliente nuevoCliente;

    std::cout << "--- AGREGAR NUEVO CLIENTE ---" << std::endl;

    if (!nuevoCliente.cargarCliente()) {
        // ---- Salimos sin guardar el cliente
        return;
    }

    if (archivo.Guardar(nuevoCliente)) {
        std::cout <<"" << std::endl;
        std::cout << "Cliente agregado exitosamente." << std::endl;
    } else {
        std::cout << "No se pudo agregar el cliente. El ID podría ya existir." << std::endl;
    }

    std::cout << std::endl;
}


void buscarCliente(ArchivoCliente& archivo) {
    int idBuscar;
    std::cout << "--- BUSCAR CLIENTE POR ID ---" << std::endl;
    std::cout << "Ingrese el ID del cliente a buscar: ";
    std::cin >> idBuscar;
    limpiarBuffer();

    int posicion = archivo.Buscar(idBuscar);
    if (posicion != -1) {
        Cliente clienteEncontrado = archivo.Leer(posicion);
        std::cout << "\nCliente encontrado:" << std::endl;
        clienteEncontrado.mostrarCliente();
    } else {
        std::cout << "Cliente con ID " << idBuscar << " no encontrado." << std::endl;
    }
    std::cout << std::endl;
}

void mostrarTodosLosClientes(ArchivoCliente& archivo) {
    std::cout << "--- LISTADO DE CLIENTES ---" << std::endl;
    int cantidad = archivo.CantidadRegistros();
    if (cantidad == 0) {
        std::cout << "No hay clientes registrados." << std::endl;
        std::cout << std::endl;
        return;
    }

    Cliente* clientes = new Cliente[cantidad];
    archivo.Leer(cantidad, clientes);

    for (int i = 0; i < cantidad; ++i) {
        std::cout << "---------------------------" << std::endl;
        clientes[i].mostrarCliente();
    }
    delete[] clientes;
    std::cout << "---------------------------" << std::endl;
    std::cout << std::endl;
}

void bajaLogicaCliente(ArchivoCliente& archivo) {
    int idBaja;
    std::cout << "--- BAJA LOGICA DE CLIENTE ---" << std::endl;
    std::cout << "Ingrese el ID del cliente a dar de baja: ";
    std::cin >> idBaja;
    limpiarBuffer();

    if (archivo.BajaLogica(idBaja)) {
        std::cout << "Cliente con ID " << idBaja << " dado de baja lógicamente (estado inactivo)." << std::endl;
    } else {
        std::cout << "No se pudo dar de baja el cliente o ya estaba inactivo." << std::endl;
    }
    std::cout << std::endl;
}

void modificarCliente(ArchivoCliente& archivo) {
    int idModificar;
    std::cout << "--- MODIFICAR CLIENTE ---" << std::endl;
    std::cout << "Ingrese el ID del cliente a modificar: ";
    std::cin >> idModificar;
    limpiarBuffer();

    int posicion = archivo.Buscar(idModificar);
    if (posicion == -1) {
        std::cout << "Cliente con ID " << idModificar << " no encontrado." << std::endl;
        std::cout << std::endl;
        return;
    }

    Cliente clienteAModificar = archivo.Leer(posicion);
    std::cout << "\nCliente actual:" << std::endl;
    clienteAModificar.mostrarCliente();

    std::string inputStr;
    int inputInt;
    bool inputBool;

    std::cout << "\nIngrese los NUEVOS datos del cliente (deje en blanco para mantener el valor actual):" << std::endl;

    std::cout << "Nuevo Nombre (" << clienteAModificar.getNombre() << "): ";
    std::getline(std::cin, inputStr);
    if (!inputStr.empty()) {
        clienteAModificar.setNombre(inputStr.c_str());
    }

    std::cout << "Nuevo Apellido (" << clienteAModificar.getApellido() << "): ";
    std::getline(std::cin, inputStr);
    if (!inputStr.empty()) {
        clienteAModificar.setApellido(inputStr.c_str());
    }

    std::cout << "Nuevo Telefono (" << clienteAModificar.getTelefono() << "): ";
    std::cin >> inputInt;
    if (!std::cin.fail() && inputInt >= 0) {
        clienteAModificar.setTelefono(inputInt);
    } else {
        std::cin.clear();
    }
    limpiarBuffer();

    std::cout << "Nuevo Email (" << clienteAModificar.getEmail() << "): ";
    std::getline(std::cin, inputStr);
    if (!inputStr.empty()) {
        clienteAModificar.setEmail(inputStr.c_str());
    }

    std::cout << "Nuevo Estado (1 para Activo, 0 para Inactivo) ("
              << (clienteAModificar.getEstado() ? "1" : "0") << "): ";
    std::cin >> inputBool;
    if (!std::cin.fail()) {
        clienteAModificar.setEstado(inputBool);
    } else {
        std::cin.clear();
    }
    limpiarBuffer();

    if (archivo.Modificar(clienteAModificar)) {
        std::cout << "Cliente modificado exitosamente." << std::endl;
    } else {
        std::cout << "No se pudo modificar el cliente." << std::endl;
    }
    std::cout << std::endl;
}

void menuClientes() {
    ArchivoCliente archivo("clientes.dat");
    int opcion;
    system("cls");

    do {

        std::cout << "****** MENU DE CLIENTES ******" << std::endl;
        std::cout << "1. NUEVO CLIENTE" << std::endl;
        std::cout << "2. BUSCAR CLIENTE POR ID" << std::endl;
        std::cout << "3. MOSTRAR TODOS LOS CLIENTES" << std::endl;
        std::cout << "4. DAR BAJA DE UN CLIENTE" << std::endl;
        std::cout << "5. MODIFICAR CLIENTE" << std::endl;
        std::cout << "0. SALIR" << std::endl;
        std::cout << "Seleccione una opcion: ";
        std::cin >> opcion;
        system("cls");

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            opcion = -1;
        } else {
            limpiarBuffer();
        }

        switch (opcion) {
            case 1: agregarCliente(archivo); break;
            case 2: buscarCliente(archivo); break;
            case 3: mostrarTodosLosClientes(archivo); break;
            case 4: bajaLogicaCliente(archivo); break;
            case 5: modificarCliente(archivo); break;

            case 0: std::cout << "Saliendo del programa..." << std::endl; break;
            default: std::cout << "Opcion invalida. Por favor, intente de nuevo." << std::endl; break;
        }

        system("pause");
        system("cls");


    } while (opcion != 0);
}
