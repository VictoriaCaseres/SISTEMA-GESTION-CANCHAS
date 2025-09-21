#ifndef ARCHIVOALQUILERCANCHA_H_INCLUDED
#define ARCHIVOALQUILERCANCHA_H_INCLUDED

#include "AlquilerCancha.h"

class ArchivoAlquilerCancha {
private:
    char nombre[30];

public:
    ArchivoAlquilerCancha(const char* n = "alquileres_canchas.dat");
    AlquilerCancha leerRegistro(int pos);
    bool agregarRegistro(AlquilerCancha reg);
    bool agregarRegistroInteractivo(Cancha* listaCanchas, int cantidad);
    bool listarTodos();
    int contarRegistros();
    void listarPorDni(int dni);
    int canchaMasAlquiladaEnMes(int mes, int& cantidadAlquileres);
    int canchaMasAlquiladaTotal(int& cantidadAlquileres);
    int canchaMasAlquiladaEnFecha(Fecha fechaBuscada);



};
#endif // ARCHIVOALQUILERCANCHA_H_INCLUDED

