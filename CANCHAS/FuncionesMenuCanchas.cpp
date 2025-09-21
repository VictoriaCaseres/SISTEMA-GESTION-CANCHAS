#include <iostream>
#include <cstring>
#include "FuncionesMenuCanchas.h"
#include "ArchivoCanchas.h"

using namespace std;

// ---- Instancias globales para manejo de canchas
ArchivoCanchas archiCancha;
Cancha cancha;
int numCancha;
int pos = 0;
float nuevoPrecio = 0;

// ---- Funcion para agregar una cancha
// Llama al metodo agregarRegistro y muestra mensaje segun resultado
void agregarCancha() {
    if (archiCancha.agregarRegistro() == 1) {
        cout << "REGISTRO DE CANCHA AGREGADO." << endl;
    } else {
        cout << "NO SE PUDO AGREGAR EL REGISTRO." << endl;
    }
}

// ---- Funcion para dar de baja logica una cancha por numero
// Pide el numero, busca la cancha, y si existe llama a bajaLogica
void bajaCancha() {
    cout << "Ingrese el numero de cancha a dar de baja: ";
    cin >> numCancha;
    pos = archiCancha.buscarCancha(numCancha);
    if (pos >= 0) {
        cancha = archiCancha.leerRegistro(pos);
        if (archiCancha.bajaLogica(numCancha)) {
            cout << "CANCHA DADA DE BAJA CORRECTAMENTE." << endl;
        } else {
            cout << "NO SE PUDO REALIZAR LA BAJA." << endl;
        }
    } else {
        cout << "CANCHA NO ENCONTRADA." << endl;
    }
}

// ---- Funcion para reactivar una cancha previamente dada de baja
// Muestra las canchas no disponibles y permite reactivar por numero
void reactivarCancha() {
    cout << "Listado de canchas NO disponibles:" << endl;
    archiCancha.listarNoDisponibles();

    cout << "Ingrese el numero de cancha a reactivar: ";
    cin >> numCancha;
    pos = archiCancha.buscarCancha(numCancha);
    if (pos >= 0) {
        cancha = archiCancha.leerRegistro(pos);
        if (archiCancha.altaLogica(numCancha)) {
            cout << "CANCHA REACTIVADA." << endl;
        } else {
            cout << "NO SE PUDO REACTIVAR LA CANCHA." << endl;
        }
    } else {
        cout << "CANCHA NO ENCONTRADA." << endl;
    }
}

// ---- Funcion para modificar el precio por hora de una cancha
// Pide el numero de cancha, muestra precio actual, pide nuevo precio y actualiza
void modificarPrecioHora() {
    cout << "Ingrese el numero de cancha a modificar: ";
    cin >> numCancha;
    pos = archiCancha.buscarCancha(numCancha);
    if (pos >= 0) {
        cancha = archiCancha.leerRegistro(pos);
        cout << "Precio actual: $" << cancha.getPrecioHora() << endl;
        cout << "Ingrese nuevo precio por hora: $";
        cin >> nuevoPrecio;
        cancha.setPrecioHora(nuevoPrecio);
        if (archiCancha.modificarRegistro(cancha, pos) == 1) {
            cout << "PRECIO ACTUALIZADO CORRECTAMENTE." << endl;
        } else {
            cout << "NO SE PUDO MODIFICAR EL REGISTRO." << endl;
        }
    } else {
        cout << "CANCHA NO ENCONTRADA." << endl;
    }
}

// ---- Funcion para listar todas las canchas disponibles
// Llama a listarCanchas y muestra mensaje si no hay registros
void listarCanchas() {
    cout << "Listado de canchas disponibles:" << endl;
    if (!archiCancha.listarCanchas()) {
        cout << "No hay canchas cargadas en el sistema.." << endl;
    }
}
