#ifndef ALQUILERPALETA_H_INCLUDED
#define ALQUILERPALETA_H_INCLUDED

#include "Paletas.h"
#include "Fecha.h"

class AlquilerPaleta {
private:
    Fecha _fechaAlquiler;
    int _horasAlquiler;
    int _dniCliente;
    char _modeloPaleta[30];
    float _precioTotal;

public:
    AlquilerPaleta();

    bool Cargar(Paleta* listaPaletas, int cantidad);
    void Mostrar();

    // Getters
    Fecha getFecha();
    int getHorasAlquiler();
    int getDniCliente();
    const char* getModeloPaleta();
    float getPrecioTotal();
};

#endif // ALQUILERPALETA_H_INCLUDED
