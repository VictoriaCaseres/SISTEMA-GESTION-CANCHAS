#ifndef ALQUILERCANCHA_H_INCLUDED
#define ALQUILERCANCHA_H_INCLUDED

#include "Fecha.h"
#include "Canchas.h"

class AlquilerCancha {
private:
    int numeroCancha;
    int dniCliente;
    int horas;
    float precioTotal;
    Fecha fecha;

public:
    AlquilerCancha();
    bool Cargar(Cancha* listaCanchas, int cantidad);
    void Mostrar();

    // Getters
    int getNumeroCancha();
    int getDniCliente();
    int getHoras();
    float getPrecioTotal();
    Fecha getFecha();
};
#endif // ALQUILERCANCHA_H_INCLUDED
