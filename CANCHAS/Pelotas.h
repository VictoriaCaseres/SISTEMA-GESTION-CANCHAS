#ifndef PELOTAS_H_INCLUDED
#define PELOTAS_H_INCLUDED

#include <iostream>
#include <cstring>

class Pelotas {
private:
    char marca[30];
    char modelo[30];
    float precioAlquiler;
    bool disponible;
    bool disponibleAlquiler;

public:
    // Setters
    void setMarca(const char* m);
    void setModelo(const char* m);
    void setPrecioAlquiler(float p);
    void setDisponible(bool d);
    void setDisponibleAlquiler(bool d);


    // Getters
    const char* getMarca();
    const char* getModelo();
    float getPrecioAlquiler();
    bool getDisponible();
    bool getDisponibleAlquiler();

    // Métodos
    bool Cargar();
    void Mostrar();
};

#endif // PELOTAS_H_INCLUDED
