#ifndef ARCHIVOALQUILERPELOTA_H_INCLUDED
#define ARCHIVOALQUILERPELOTA_H_INCLUDED

#include "AlquilerPelota.h"

class ArchivoAlquilerPelota {
private:
    const char* nombre = "alquileres_pelota.dat";
    const int tamanioRegistro = sizeof(AlquilerPelota);

public:
    int agregarRegistro(AlquilerPelota reg);
    int agregarRegistroInteractivo(Pelotas* lista, int cantidad);

    AlquilerPelota leerRegistro(int pos);
    int contarRegistros();
    void listarTodos();
};

#endif // ARCHIVOALQUILERPELOTA_H_INCLUDED
