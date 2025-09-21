#pragma once
#include <string>


class Fecha {
private:
    int _dia;
    int _mes;
    int _anio;

    // Métodos privados para validación interna
    bool esBisiesto(int anio);
    bool esFechaValida(int dia, int mes, int anio);

public:
    // Constructores
    Fecha(); // Constructor por defecto
    Fecha(int dia, int mes, int anio); // Constructor con parámetros

    // Métodos getters
    int getDia();
    int getMes();
    int getAnio();

    // Métodos setters con validación
    bool setDia(int dia);
    bool setMes(int mes);
    bool setAnio(int anio);

    // Método para convertir la fecha a string
    std::string toString();

    // Método para cargar la fecha desde la entrada del usuario con validación
    void Cargar();
};
