#ifndef ARCHIVOPALETAS_H_INCLUDED
#define ARCHIVOPALETAS_H_INCLUDED

#include "Paletas.h"
#include <iostream>
#include <cstring>

class ArchivoPaletas {
private:
    char nombre[50];
    int tamanioRegistro;

public:
    ArchivoPaletas(const char* _nombre = "paletas.dat") {
        strcpy(nombre, _nombre);
        tamanioRegistro = sizeof(Paleta);
    }

    int agregarRegistro(Paleta reg);
    int agregarRegistro();  // desde método Cargar()
    Paleta leerRegistro(int pos);
    int modificarRegistro(Paleta reg, int pos);
    int buscarPaleta(const char* modelo); // ← modelo = ID
    bool altaLogica(const char* modelo);
    bool listarPaletas();
    bool listarNoDisponibles();
    int contarRegistros();
    bool marcarComoDisponibleAlquiler(const char* modelo);
    bool listarNoDisponiblesAlquiler();
};

#endif // ARCHIVOPALETAS_H_INCLUDED
