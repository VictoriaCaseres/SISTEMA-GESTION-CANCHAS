#ifndef PALETAS_H_INCLUDED
#define PALETAS_H_INCLUDED

#include <iostream>
#include <cstring>

class Paleta {
private:
    char marca[30];
    char modelo[30];         // modelo = ID único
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

#endif // PALETAS_H_INCLUDED
