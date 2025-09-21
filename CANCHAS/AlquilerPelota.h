#ifndef ALQUILERPELOTA_H_INCLUDED
#define ALQUILERPELOTA_H_INCLUDED

#include "Pelotas.h"
#include "Fecha.h"

class AlquilerPelota {
private:
    Fecha _fechaAlquiler;
    int _horasAlquiler;
    int _dniCliente;
    char _modeloPelota[30];
    float _precioTotal;

public:
    AlquilerPelota();

    bool Cargar(Pelotas* listaPelotas, int cantidad);
    void Mostrar();

    // Getters
    Fecha getFecha();
    int getHorasAlquiler();
    int getDniCliente();
    const char* getModeloPelota();
    float getPrecioTotal();
};


#endif // ALQUILERPELOTA_H_INCLUDED
