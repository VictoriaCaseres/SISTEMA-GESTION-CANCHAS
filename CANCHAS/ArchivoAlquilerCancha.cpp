// ---- Inclusiones necesarias
#include "ArchivoAlquilerCancha.h"
#include <fstream>
#include <iostream>
#include <cstdlib>
#include <cstring>

using namespace std;

// ---- Constructor con nombre de archivo por parametro
ArchivoAlquilerCancha::ArchivoAlquilerCancha(const char* n) {
    strcpy(nombre, n);
}

// ---- Agregar un registro al final del archivo
bool ArchivoAlquilerCancha::agregarRegistro(AlquilerCancha reg) {
    FILE* pArchivo = fopen(nombre, "ab");
    if (pArchivo == NULL) {
        return false;
    }
    size_t elementosEscritos = fwrite(&reg, sizeof(AlquilerCancha), 1, pArchivo);
    fclose(pArchivo);
    return elementosEscritos == 1;
}

// ---- Agregar un registro de manera interactiva usando lista de canchas
bool ArchivoAlquilerCancha::agregarRegistroInteractivo(Cancha* listaCanchas, int cantidad) {
    AlquilerCancha alquiler;
    if (alquiler.Cargar(listaCanchas, cantidad)) {
        return agregarRegistro(alquiler);
    }
    return false;
}

// ---- Listar todos los registros de alquileres en el archivo
bool ArchivoAlquilerCancha::listarTodos() {
    FILE* pArchivo = fopen(nombre, "rb");
    if (pArchivo == NULL) {
        cout << "NO SE ENCONTRARON REGISTROS DE ALQUILERES" << endl;
        return false;
    }

    AlquilerCancha alquiler;
    while (fread(&alquiler, sizeof(AlquilerCancha), 1, pArchivo) == 1) {
        alquiler.Mostrar();
    }

    fclose(pArchivo);
    return true;
}

// ---- Contar cantidad de registros en el archivo
int ArchivoAlquilerCancha::contarRegistros() {
    FILE* pArchivo = fopen(nombre, "rb");
    if (pArchivo == NULL) return 0;

    fseek(pArchivo, 0, SEEK_END);
    long tam = ftell(pArchivo);
    fclose(pArchivo);

    if (tam <= 0) return 0;
    return tam / sizeof(AlquilerCancha);
}

// ---- Leer un registro por posicion
AlquilerCancha ArchivoAlquilerCancha::leerRegistro(int pos) {
    AlquilerCancha reg;
    FILE* pArchivo = fopen(nombre, "rb");
    if (pArchivo == NULL) return reg;

    fseek(pArchivo, pos * sizeof(AlquilerCancha), SEEK_SET);
    fread(&reg, sizeof(AlquilerCancha), 1, pArchivo);
    fclose(pArchivo);

    return reg;
}

// ---- Listar alquileres por DNI del cliente
void ArchivoAlquilerCancha::listarPorDni(int dni) {
    int total = contarRegistros();

    if (total == 0) {
        cout << "No hay registros de alquiler.\n";
        return;
    }

    bool encontrado = false;

    for (int i = 0; i < total; ++i) {
        AlquilerCancha alquiler = leerRegistro(i);
        if (alquiler.getDniCliente() == dni) {
            alquiler.Mostrar();
            encontrado = true;
        }
    }

    if (!encontrado) {
        cout << "No se encontraron alquileres para el DNI: " << dni << endl;
    }
}

// ---- Buscar la cancha mas alquilada en un mes especifico
int ArchivoAlquilerCancha::canchaMasAlquiladaEnMes(int mes, int& cantidadAlquileres) {
    int total = contarRegistros();
    if (total == 0) {
        cout << "No hay registros de alquiler.\n";
        cantidadAlquileres = 0;
        return -1;
    }

    const int MAX_CANCHAS = 100;
    int contadorCanchas[MAX_CANCHAS] = {};

    for (int i = 0; i < total; ++i) {
        AlquilerCancha alquiler = leerRegistro(i);
        Fecha fecha = alquiler.getFecha();
        if (fecha.getMes() == mes) {
            int numero = alquiler.getNumeroCancha();
            if (numero >= 1 && numero < MAX_CANCHAS) {
                contadorCanchas[numero]++;
            }
        }
    }

    int canchaMasAlquilada = -1;
    int maxAlquileres = 0;

    for (int i = 1; i < MAX_CANCHAS; ++i) {
        if (contadorCanchas[i] > maxAlquileres) {
            maxAlquileres = contadorCanchas[i];
            canchaMasAlquilada = i;
        }
    }

    cantidadAlquileres = maxAlquileres;

    if (canchaMasAlquilada == -1 || cantidadAlquileres == 0) {
        cout << "No hubo alquileres en el mes indicado.\n";
        cantidadAlquileres = 0;
    }

    return canchaMasAlquilada;
}


// ---- Buscar la cancha mas alquilada en todo el historial
int ArchivoAlquilerCancha::canchaMasAlquiladaTotal(int& cantidadAlquileres) {
    int total = contarRegistros();
    if (total == 0) {
        cout << "No hay registros de alquiler.\n";
        cantidadAlquileres = 0;
        return -1;
    }

    const int MAX_CANCHAS = 16;
    int contadorCanchas[MAX_CANCHAS] = {}; // índices 1 a 15 válidos

    for (int i = 0; i < total; ++i) {
        AlquilerCancha alquiler = leerRegistro(i);
        int numero = alquiler.getNumeroCancha();
        if (numero >= 1 && numero <= 15) {
            contadorCanchas[numero]++;
        }
    }

    int canchaMasAlquilada = -1;
    int maxAlquileres = 0;

    for (int i = 1; i <= 15; ++i) {
        if (contadorCanchas[i] > maxAlquileres) {
            maxAlquileres = contadorCanchas[i];
            canchaMasAlquilada = i;
        }
    }

    if (canchaMasAlquilada == -1) {
        cout << "No se encontraron alquileres.\n";
        cantidadAlquileres = 0;
    } else {
        cantidadAlquileres = maxAlquileres;
    }

    return canchaMasAlquilada;
}


// ---- Buscar la cancha mas alquilada en una fecha especifica
int ArchivoAlquilerCancha::canchaMasAlquiladaEnFecha(Fecha fechaBuscada) {
    const int MAX_CANCHAS = 15;
    int contador[MAX_CANCHAS] = {};
    int total = contarRegistros();

    for (int i = 0; i < total; ++i) {
        AlquilerCancha alquiler = leerRegistro(i);
        Fecha f = alquiler.getFecha();
        if (f.getDia() == fechaBuscada.getDia() &&
            f.getMes() == fechaBuscada.getMes() &&
            f.getAnio() == fechaBuscada.getAnio()) {

            int num = alquiler.getNumeroCancha();
            if (num >= 1 && num < MAX_CANCHAS) {
                contador[num]++;
            }
        }
    }

    int masVeces = 0;
    int cancha = -1;

    for (int i = 1; i < MAX_CANCHAS; ++i) {
        if (contador[i] > masVeces) {
            masVeces = contador[i];
            cancha = i;
        }
    }

    return cancha;
}
