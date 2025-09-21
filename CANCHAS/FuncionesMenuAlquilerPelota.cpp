#include <iostream>
#include "FuncionesMenuAlquilerPelota.h"
#include "ArchivoAlquilerPelota.h"
#include "ArchivoPelotas.h"

using namespace std;

// ---- Funcion para registrar un nuevo alquiler de pelota
// Carga las pelotas disponibles para alquiler, pide datos y guarda el alquiler
void registrarAlquilerPelota() {
    ArchivoPelotas archiPelota;
    ArchivoAlquilerPelota archiAlquiler;

    int cantidad = archiPelota.contarRegistros();
    if (cantidad <= 0) {
        cout << "No hay pelotas cargadas en el sistema." << endl;
        return;
    }

    Pelotas* lista = new Pelotas[cantidad];
    int j = 0;

    // ---- Filtra las pelotas disponibles para alquiler
    for (int i = 0; i < cantidad; ++i) {
        Pelotas p = archiPelota.leerRegistro(i);
        if (p.getDisponible() && p.getDisponibleAlquiler()) {
            lista[j++] = p;
        }
    }

    if (j == 0) {
        cout << "No hay pelotas disponibles para alquilar." << endl;
        delete[] lista;
        return;
    }

    archiAlquiler.agregarRegistroInteractivo(lista, j);

    delete[] lista;
}

// ---- Funcion para listar todos los alquileres de pelotas registrados en el sistema
void listarAlquileresPelota() {
    ArchivoAlquilerPelota archi;
    archi.listarTodos();
}

// ---- Funcion para liberar una pelota que estaba en uso (la marca como disponible para alquiler)
// Muestra las pelotas en uso y permite elegir cual liberar por modelo
void liberarPelota() {
    ArchivoPelotas archivo;

    cout << "\n--- PELOTAS EN USO ---\n";
    bool hay = archivo.listarNoDisponiblesAlquiler();
    if (!hay) {
        cout << "No hay pelotas en uso.\n";
        return;
    }

    char modelo[30];
    bool liberada = false;

    // ---- Pide modelo a liberar hasta que sea valido o se cancela con '0'
    do {
        cout << "\nIngrese el modelo de la pelota que desea liberar (o '0' para volver): ";
        cin.ignore();  // Limpiar buffer si venis de un cin >> anterior
        cin.getline(modelo, 30);

        if (strcmp(modelo, "0") == 0) {
            return;
        }

        bool resultado = archivo.marcarComoDisponibleAlquiler(modelo);

        if (resultado) {
            cout << "La pelota modelo '" << modelo << "' ahora esta disponible para alquiler.\n";
            liberada = true;
        } else {
            cout << "No se pudo liberar la pelota. Verifique si el modelo es correcto o si ya esta disponible.\n";
        }

    } while (!liberada);
}
