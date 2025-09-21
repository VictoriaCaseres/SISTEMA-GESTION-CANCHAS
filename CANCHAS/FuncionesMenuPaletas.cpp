#include <iostream>
#include <cstring>
#include "FuncionesMenuPaletas.h"
#include "ArchivoPaletas.h"

using namespace std;

// ---- Variables globales para manejo de paletas
ArchivoPaletas archiPaleta;
Paleta paleta;
char modeloPaleta[30];
int posPaleta = 0;
float nuevoPrecioPaleta = 0;

// ---- Funcion para agregar una nueva paleta
// Llama a agregarRegistro y muestra mensaje segun resultado
void agregarPaleta() {
    if (archiPaleta.agregarRegistro() == 1) {
        cout << "REGISTRO DE PALETA AGREGADO." << endl;
    } else {
        cout << "NO SE PUDO AGREGAR EL REGISTRO." << endl;
    }
}

// ---- Funcion para dar de baja logica una paleta por modelo
// Pide el modelo, busca la paleta, la marca no disponible y modifica registro
void bajaPaleta() {
    cout << "Ingrese el modelo (ID) de la paleta a dar de baja: ";
    cin.ignore();
    cin.getline(modeloPaleta, 30);

    posPaleta = archiPaleta.buscarPaleta(modeloPaleta);
    if (posPaleta >= 0) {
        paleta = archiPaleta.leerRegistro(posPaleta);
        paleta.setDisponible(false);
        if (archiPaleta.modificarRegistro(paleta, posPaleta)) {
            cout << "PALETA DADA DE BAJA CORRECTAMENTE." << endl;
        } else {
            cout << "NO SE PUDO REALIZAR LA BAJA." << endl;
        }
    } else {
        cout << "PALETA NO ENCONTRADA." << endl;
    }
}

// ---- Funcion para reactivar una paleta dada de baja
// Muestra paletas no disponibles, pide modelo y la reactiva si existe
void reactivarPaleta() {
    cout << "Listado de paletas NO disponibles:" << endl;
    archiPaleta.listarNoDisponibles();

    cout << "Ingrese el modelo (ID) de la paleta a reactivar: ";
    cin.ignore();
    cin.getline(modeloPaleta, 30);

    posPaleta = archiPaleta.buscarPaleta(modeloPaleta);
    if (posPaleta >= 0) {
        paleta = archiPaleta.leerRegistro(posPaleta);
        if (archiPaleta.altaLogica(modeloPaleta)) {
            cout << "PALETA REACTIVADA." << endl;
        } else {
            cout << "NO SE PUDO REACTIVAR LA PALETA." << endl;
        }
    } else {
        cout << "PALETA NO ENCONTRADA." << endl;
    }
}

// ---- Funcion para modificar el precio de alquiler de una paleta
// Pide el modelo, muestra precio actual, pide nuevo precio y actualiza
void modificarPrecioAlquiler() {
    cout << "Ingrese el modelo (ID) de la paleta a modificar: ";
    cin.ignore();
    cin.getline(modeloPaleta, 30);

    posPaleta = archiPaleta.buscarPaleta(modeloPaleta);
    if (posPaleta >= 0) {
        paleta = archiPaleta.leerRegistro(posPaleta);
        cout << "Precio actual: $" << paleta.getPrecioAlquiler() << endl;
        cout << "Ingrese nuevo precio de alquiler: $";
        cin >> nuevoPrecioPaleta;
        paleta.setPrecioAlquiler(nuevoPrecioPaleta);
        if (archiPaleta.modificarRegistro(paleta, posPaleta) == 1) {
            cout << "PRECIO ACTUALIZADO CORRECTAMENTE." << endl;
        } else {
            cout << "NO SE PUDO MODIFICAR EL REGISTRO." << endl;
        }
    } else {
        cout << "PALETA NO ENCONTRADA." << endl;
    }
}

// ---- Funcion para listar todas las paletas cargadas
// Muestra mensaje si no se puede abrir el archivo o si no hay registros
void listarPaletas() {
    cout << "Listado de paletas:" << endl;
    if (!archiPaleta.listarPaletas()) {
        cout << "NO HAY PALETAS REGISTRADAS." << endl;
    }
}
