#include <iostream>
#include "Fecha.h"
#include <limits>

using namespace std;

// Implementación del constructor por defecto
Fecha::Fecha() {
    _dia = 0;
    _mes = 0;
    _anio = 0;
}

// Implementación del constructor con parámetros
Fecha::Fecha(int dia, int mes, int anio) {
    if (esFechaValida(dia, mes, anio)) {
        _dia = dia;
        _mes = mes;
        _anio = anio;
    } else {
        _dia = 0;
        _mes = 0;
        _anio = 0;
        std::cout << "Advertencia: La fecha inicial proporcionada (" << dia << "/" << mes << "/" << anio << ") no es válida. Inicializando a 0/0/0." << std::endl;
    }
}

// Implementación del método privado esBisiesto
bool Fecha::esBisiesto(int anio) {
    return (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
}


bool Fecha::esFechaValida(int dia, int mes, int anio) {
    if (anio < 1900 || anio > 2100) { // Rango de años ajustable
        return false;
    }
    if (mes < 1 || mes > 12) {
        return false;
    }
    if (dia < 1) {
        return false;
    }

    int diasEnMes[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (esBisiesto(anio)) {
        diasEnMes[2] = 29; // Febrero tiene 29 días en año bisiesto
    }

    if (dia > diasEnMes[mes]) {
        return false;
    }
    return true;
}

// Implementación de los métodos getters
int Fecha::getDia() {
    return _dia;
}

int Fecha::getMes() {
    return _mes;
}

int Fecha::getAnio() {
    return _anio;
}

// Implementación de los métodos setters con validación
bool Fecha::setDia(int dia) {
    if (esFechaValida(dia, _mes, _anio)) {
        _dia = dia;
        return true;
    }
    std::cout << "Error: El día " << dia << " no es válido para la fecha actual (" << _dia << "/" << _mes << "/" << _anio << ").\n";
    return false;
}

bool Fecha::setMes(int mes) {
    if (esFechaValida(_dia, mes, _anio)) {
        _mes = mes;
        return true;
    }
    std::cout << "Error: El mes " << mes << " no es valido para la fecha actual (" << _dia << "/" << _mes << "/" << _anio << ").\n";
    return false;
}

bool Fecha::setAnio(int anio) {
    if (esFechaValida(_dia, _mes, anio)) {
        _anio = anio;
        return true;
    }
    std::cout << "Error: El anio " << anio << " no es valido para la fecha actual (" << _dia << "/" << _mes << "/" << _anio << ").\n";
    return false;
}

// Implementación del método toString
std::string Fecha::toString() {
    return std::to_string(_dia) + "/" + std::to_string(_mes) + "/" + std::to_string(_anio);
}

// Implementación del método Cargar con validación interactiva y mensajes específicos
void Fecha::Cargar() {
    std::cout << "Ingrese la fecha:\n";
    int diaTemp, mesTemp, anioTemp;
    bool entradaValida;

    // --- Validar Año ---
    do {
        std::cout << "Anio (1900-2100): ";
        std::cin >> anioTemp;
        entradaValida = true; // Asumimos que la entrada es válida inicialmente

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Entrada invalida. Por favor, ingrese un numero para el año." << std::endl;
            entradaValida = false;
        } else if (anioTemp < 1900 || anioTemp > 2100) {
            std::cout << "Error: El anio debe estar entre 1900 y 2100." << std::endl;
            entradaValida = false;
        }
    } while (!entradaValida);
    _anio = anioTemp; // Asignamos el año una vez validado individualmente

    // --- Validar Mes ---
    do {
        std::cout << "Mes (1-12): ";
        std::cin >> mesTemp;
        entradaValida = true; // Resetear bandera

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Entrada invalida. Por favor, ingrese un numero para el mes." << std::endl;
            entradaValida = false;
        } else if (mesTemp < 1 || mesTemp > 12) {
            std::cout << "Error: El mes debe estar entre 1 y 12." << std::endl;
            entradaValida = false;
        }
    } while (!entradaValida);
    _mes = mesTemp; // Asignamos el mes una vez validado individualmente

    // --- Validar Dia ---
    do {
        std::cout << "Dia: ";
        std::cin >> diaTemp;
        entradaValida = true; // Resetear bandera

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Entrada invalida. Por favor, ingrese un número para el dia." << std::endl;
            entradaValida = false;
        } else if (!esFechaValida(diaTemp, _mes, _anio)) {
            // Aquí usamos esFechaValida para comprobar la validez del día con el mes y año ya validados
            // Nota: esFechaValida también revisa el rango de año y mes, pero como ya los hemos validado
            // en los bucles anteriores, esta llamada se centrará en la validez del día para el mes/año dados.
            std::cout << "Error: El dia " << diaTemp << " no es valido para el mes " << _mes << " y anio " << _anio << "." << std::endl;
            entradaValida = false;
        }
    } while (!entradaValida);
    _dia = diaTemp; // Asignamos el día una vez validado individualmente

    std::cout << "Fecha cargada exitosamente: " << toString() << std::endl;
}
