#ifndef ARCHIVOALQUILERPALETA_H_INCLUDED
#define ARCHIVOALQUILERPALETA_H_INCLUDED

#include "AlquilerPaletas.h"

class ArchivoAlquilerPaleta {
private:
    const char* nombre = "alquileres_paleta.dat";
    const int tamanioRegistro = sizeof(AlquilerPaleta);

public:
    int agregarRegistro(AlquilerPaleta reg);
    int agregarRegistroInteractivo(Paleta* lista, int cantidad);

    AlquilerPaleta leerRegistro(int pos);
    int contarRegistros();
    void listarTodos();
};

#endif // ARCHIVOALQUILERPALETA_H_INCLUDED
