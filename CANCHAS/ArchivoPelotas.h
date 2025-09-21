#ifndef ARCHIVOPELOTAS_H_INCLUDED
#define ARCHIVOPELOTAS_H_INCLUDED

#include "Pelotas.h"
#include <iostream>
#include <cstring>

class ArchivoPelotas {
private:
    char nombre[50];
    int tamanioRegistro;

public:
    ArchivoPelotas(const char* _nombre = "pelotas.dat") {
        strcpy(nombre, _nombre);
        tamanioRegistro = sizeof(Pelotas);
    }

    int agregarRegistro(Pelotas reg);
    int agregarRegistro();
    Pelotas leerRegistro(int pos);
    int modificarRegistro(Pelotas reg, int pos);
    int buscarPelotas(const char* modelo);
    bool bajaLogica(const char* modelo);
    bool altaLogica(const char* modelo);
    bool listarPelotas();
    bool listarNoDisponibles();
    int contarRegistros();
    bool listarNoDisponiblesAlquiler();
    bool marcarComoDisponibleAlquiler(const char* modelo);
};

#endif // ARCHIVOPELOTAS_H_INCLUDED
