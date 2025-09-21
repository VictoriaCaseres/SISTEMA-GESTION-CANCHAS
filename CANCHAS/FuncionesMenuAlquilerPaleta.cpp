#include <iostream>
#include "FuncionesMenuAlquilerPaleta.h"
#include "ArchivoAlquilerPaleta.h"
#include "ArchivoPaletas.h"

using namespace std;

// ---- Funcion para registrar un nuevo alquiler de paleta
// Carga las paletas disponibles para alquiler, pide datos y guarda el alquiler
void registrarAlquilerPaleta() {
    ArchivoPaletas archiPaleta;
    ArchivoAlquilerPaleta archiAlquiler;

    int cantidad = archiPaleta.contarRegistros();
    if (cantidad <= 0) {
        cout << "No hay paletas cargadas en el sistema." << endl;
        return;
    }

    Paleta* lista = new Paleta[cantidad];
    int j = 0;

    // ---- Filtra las paletas disponibles para alquiler
    for (int i = 0; i < cantidad; ++i) {
        Paleta p = archiPaleta.leerRegistro(i);
        if (p.getDisponible() && p.getDisponibleAlquiler()) {
            lista[j++] = p;
        }
    }

    if (j == 0) {
        cout << "No hay paletas disponibles para alquilar." << endl;
        delete[] lista;
        return;
    }

    archiAlquiler.agregarRegistroInteractivo(lista, j);

    delete[] lista;
}

// ---- Funcion para listar todos los alquileres de paletas registrados en el sistema
void listarAlquileresPaleta() {
    ArchivoAlquilerPaleta archi;
    archi.listarTodos();
}

// ---- Funcion para liberar una paleta que estaba en uso (la marca como disponible para alquiler)
// Muestra las paletas en uso y permite elegir cual liberar por modelo
void liberarPaleta() {
    ArchivoPaletas archivo;

    cout << "\n--- PALETAS EN USO ---\n";
    bool hay = archivo.listarNoDisponiblesAlquiler();

    if (!hay) {
        cout << "No hay paletas en uso.\n";
        return;
    }

    char modelo[30];
    bool liberada = false;

    // ---- Pide modelo a liberar hasta que sea valido o se cancela con '0'
    do {
        cout << "\nIngrese el modelo de la paleta que desea liberar (o '0' para volver): ";
        cin.ignore();  // Limpiar buffer si venis de un cin >> anterior
        cin.getline(modelo, 30);

        if (strcmp(modelo, "0") == 0) {
            return;
        }

        bool resultado = archivo.marcarComoDisponibleAlquiler(modelo);

        if (resultado) {
            cout << "La paleta modelo '" << modelo << "' ahora esta disponible para alquiler.\n";
            liberada = true;
        } else {
            cout << "No se pudo liberar la paleta. Verifique si el modelo es correcto o si ya esta disponible.\n";
        }

    } while (!liberada);
}
