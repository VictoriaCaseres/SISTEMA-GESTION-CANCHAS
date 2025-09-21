#include <iostream>
#include <cstdlib>
#include "FuncionesMenuPelotas.h"
#include "ArchivoPelotas.h"

using namespace std;

// ---- Variables globales para manejo de pelotas
ArchivoPelotas archiPelotas;
Pelotas pelota;
char modeloPelota[30];
int posPelota = 0;
float nuevoPrecioPelota = 0;

// ---- Funcion para agregar una nueva pelota
void agregarPelota() {
    if (archiPelotas.agregarRegistro() == 1) {
        cout << "REGISTRO DE PELOTA AGREGADO." << endl;
    } else {
        cout << "NO SE PUDO AGREGAR EL REGISTRO." << endl;
    }
}

// ---- Funcion para dar de baja logica una pelota por modelo
void bajaPelota() {
    cout << "Ingrese el modelo (ID) de la pelota a dar de baja: ";
    cin.ignore();
    cin.getline(modeloPelota, 30);

    posPelota = archiPelotas.buscarPelotas(modeloPelota);
    if (posPelota >= 0) {
        pelota = archiPelotas.leerRegistro(posPelota);
        if (archiPelotas.bajaLogica(modeloPelota)) {
            cout << "PELOTA DADA DE BAJA CORRECTAMENTE." << endl;
        } else {
            cout << "NO SE PUDO REALIZAR LA BAJA." << endl;
        }
    } else {
        cout << "PELOTA NO ENCONTRADA." << endl;
    }
}

// ---- Funcion para reactivar una pelota dada de baja
void reactivarPelota() {
    cout << "Listado de pelotas NO disponibles:" << endl;
    archiPelotas.listarNoDisponibles();

    cout << "Ingrese el modelo (ID) de la pelota a reactivar: ";
    cin.ignore();
    cin.getline(modeloPelota, 30);

    posPelota = archiPelotas.buscarPelotas(modeloPelota);
    if (posPelota >= 0) {
        pelota = archiPelotas.leerRegistro(posPelota);
        if (archiPelotas.altaLogica(modeloPelota)) {
            cout << "PELOTA REACTIVADA." << endl;
        } else {
            cout << "NO SE PUDO REACTIVAR LA PELOTA." << endl;
        }
    } else {
        cout << "PELOTA NO ENCONTRADA." << endl;
    }
}

// ---- Funcion para modificar el precio de alquiler de una pelota
void modificarPrecioAlquilerPelota() {
    cout << "Ingrese el modelo (ID) de la pelota a modificar: ";
    cin.ignore();
    cin.getline(modeloPelota, 30);

    posPelota = archiPelotas.buscarPelotas(modeloPelota);

    if (posPelota >= 0) {
        pelota = archiPelotas.leerRegistro(posPelota);
        cout << "Precio actual: $" << pelota.getPrecioAlquiler() << endl;
        cout << "Ingrese nuevo precio de alquiler: $";
        cin >> nuevoPrecioPelota;

        pelota.setPrecioAlquiler(nuevoPrecioPelota);

        if (archiPelotas.modificarRegistro(pelota, posPelota) == 1) {
            cout << "PRECIO ACTUALIZADO CORRECTAMENTE." << endl;
        } else {
            cout << "NO SE PUDO MODIFICAR EL REGISTRO." << endl;
        }
    } else {
        cout << "PELOTA NO ENCONTRADA." << endl;
    }
}

// ---- Funcion para listar todas las pelotas cargadas
void listarPelotas() {
    cout << "Listado de pelotas disponibles:" << endl;
    if (!archiPelotas.listarPelotas()) {
        cout << "NO SE HAN CARGADO PELOTAS." << endl;
    }
}
