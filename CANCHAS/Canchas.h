#ifndef CANCHAS_H_INCLUDED
#define CANCHAS_H_INCLUDED
#include <iostream>
#include <cstdlib>
#pragma once

#include <iostream>
using namespace std;

class Cancha {
private:
    int numeroCancha;
    int tipo;
    bool disponible;
    float precioHora;
    bool disponibleAlquiler;

public:
    // Setters
    void setNumeroCancha(int num);
    void setTipo(int t);
    void setDisponible(bool disp);
    void setPrecioHora(float precio);
    void setDisponibleAlquiler(bool disp);


    // Getters
    int getNumeroCancha();
    int getTipo();
    bool getDisponible();
    float getPrecioHora();
    bool getDisponibleAlquiler();

    // Métodos
    bool Cargar(int _num = 0);
    void Mostrar();
};

#endif // CANCHAS_H_INCLUDED
