#include <iostream>
#include <cstdlib>
#include <cstring>

#include "ArchivoPelotas.h"

using namespace std;

// ---- Método para agregar un nuevo registro de Pelota
int ArchivoPelotas::agregarRegistro() {
    Pelotas obj;
    int escribio = 0;

    // ---- Cargar datos de pelota desde entrada usuario
    if (obj.Cargar()) {

        // ---- Verificamos si ya existe una pelota con el mismo modelo
        if (buscarPelotas(obj.getModelo()) >= 0) {
            cout << "ERROR: Ya existe una pelota con el modelo '" << obj.getModelo() << "'." << endl;
            return 0;
        }

        FILE* p = fopen(nombre, "ab");
        if (p == nullptr) return -1;

        // ---- Escribir nueva pelota al final del archivo
        escribio = fwrite(&obj, tamanioRegistro, 1, p);
        fclose(p);
    }

    return escribio;
}

// ---- Método para buscar una pelota por modelo y devolver su posición en archivo
int ArchivoPelotas::buscarPelotas(const char* modeloBuscado) {
    Pelotas obj;
    FILE* p = fopen(nombre, "rb");
    if (p == nullptr) return -2;

    int pos = 0;
    // ---- Leer registros secuencialmente hasta encontrar modelo buscado
    while (fread(&obj, tamanioRegistro, 1, p) == 1) {
        if (strcmp(obj.getModelo(), modeloBuscado) == 0) {
            fclose(p);
            return pos;
        }
        pos++;
    }

    fclose(p);
    return -1;  // ---- No encontrado
}

// ---- Método para leer un registro en una posición específica
Pelotas ArchivoPelotas::leerRegistro(int pos) {
    Pelotas obj;
    FILE* p = fopen(nombre, "rb");

    // ---- Si no se puede abrir el archivo, marcar modelo inválido
    if (p == nullptr) {
        obj.setModelo("MODELO_NO_VALIDO");
        return obj;
    }

    // ---- Posicionar y leer registro solicitado
    fseek(p, pos * tamanioRegistro, SEEK_SET);
    fread(&obj, tamanioRegistro, 1, p);
    fclose(p);
    return obj;
}

// ---- Método para modificar un registro existente en una posición
int ArchivoPelotas::modificarRegistro(Pelotas reg, int pos) {
    FILE* p = fopen(nombre, "rb+");
    if (p == nullptr) return -1;

    // ---- Posicionar y sobrescribir registro
    fseek(p, pos * tamanioRegistro, SEEK_SET);
    int r = fwrite(&reg, tamanioRegistro, 1, p);
    fclose(p);
    return r;
}

// ---- Método para dar de baja lógica una pelota (marcar como no disponible)
bool ArchivoPelotas::bajaLogica(const char* modelo) {
    int pos = buscarPelotas(modelo);
    if (pos == -1) return false;

    Pelotas reg = leerRegistro(pos);
    reg.setDisponible(false);
    return modificarRegistro(reg, pos);
}

// ---- Método para dar de alta lógica una pelota (marcar como disponible)
bool ArchivoPelotas::altaLogica(const char* modelo) {
    int pos = buscarPelotas(modelo);
    if (pos == -1) return false;

    Pelotas reg = leerRegistro(pos);
    reg.setDisponible(true);
    return modificarRegistro(reg, pos);
}

// ---- Método para listar todas las pelotas disponibles en archivo
bool ArchivoPelotas::listarPelotas() {
    Pelotas obj;
    FILE* p = fopen(nombre, "rb");
    if (p == nullptr) return false;

    // ---- Leer y mostrar solo pelotas disponibles
    while (fread(&obj, tamanioRegistro, 1, p) == 1) {
        if (obj.getDisponible()) {
            obj.Mostrar();
        }
    }

    fclose(p);
    return true;
}

// ---- Método para listar pelotas que no están disponibles (baja lógica)
bool ArchivoPelotas::listarNoDisponibles() {
    Pelotas obj;
    FILE* p = fopen(nombre, "rb");
    if (p == nullptr) return false;

    // ---- Leer y mostrar solo pelotas no disponibles
    while (fread(&obj, tamanioRegistro, 1, p) == 1) {
        if (!obj.getDisponible()) {
            obj.Mostrar();
        }
    }

    fclose(p);
    return true;
}

// ---- Método para contar la cantidad total de registros en el archivo
int ArchivoPelotas::contarRegistros() {
    FILE* p = fopen(nombre, "rb");
    if (p == nullptr) return -1;

    // ---- Posicionar al final y obtener tamaño para calcular cantidad
    fseek(p, 0, SEEK_END);
    int tam = ftell(p);
    fclose(p);
    return tam / tamanioRegistro;
}

// ---- Método para marcar una pelota como disponible para alquiler
bool ArchivoPelotas::marcarComoDisponibleAlquiler(const char* modelo) {
    int pos = buscarPelotas(modelo);
    if (pos == -1) return false;

    Pelotas reg = leerRegistro(pos);
    reg.setDisponibleAlquiler(true);
    return modificarRegistro(reg, pos);
}

// ---- Método para listar pelotas no disponibles para alquiler
bool ArchivoPelotas::listarNoDisponiblesAlquiler() {
    Pelotas obj;
    FILE* p = fopen(nombre, "rb");
    if (p == nullptr) return false;

    bool hay = false;
    // ---- Mostrar solo pelotas cuyo flag de disponibilidad para alquiler sea falso
    while (fread(&obj, tamanioRegistro, 1, p) == 1) {
        if (!obj.getDisponibleAlquiler()) {
            obj.Mostrar();
            hay = true;
        }
    }

    fclose(p);
    return hay;
}
