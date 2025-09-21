#ifndef ARCHIVOCANCHAS_H_INCLUDED
#define ARCHIVOCANCHAS_H_INCLUDED

#include "Canchas.h"
#include <iostream>
#include <cstring>

class ArchivoCanchas {
private:
    char nombre[50];
    int tamanioRegistro;

public:
    ArchivoCanchas(const char* _nombre = "canchas.dat") {
        strcpy(nombre, _nombre);
        tamanioRegistro = sizeof(Cancha);
    }

    int agregarRegistro(Cancha reg);
    int agregarRegistro();
    int buscarCancha(int numeroCancha);
    Cancha leerRegistro(int pos);
    int modificarRegistro(Cancha reg, int pos);
    bool bajaLogica(int numeroCancha);
    bool altaLogica(int numeroCancha);
    bool listarCanchas();
    bool listarNoDisponibles();
    bool listarNoDisponiblesAlquiler();
    int contarRegistros();
    bool marcarCanchaComoDisponible(int numeroCancha);
    bool estaEnUso(int nroCancha);
};

#endif // ARCHIVOCANCHAS_H_INCLUDED
