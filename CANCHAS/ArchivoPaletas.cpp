#include "ArchivoPaletas.h"

using namespace std;

// ---- Método para agregar un nuevo registro de Paleta
int ArchivoPaletas::agregarRegistro() {
    Paleta obj;
    int escribio = 0;

    // ---- Cargar datos de paleta desde entrada usuario
    if (obj.Cargar()) {
        // ---- Verificamos si ya existe una paleta con el mismo modelo
        if (buscarPaleta(obj.getModelo()) >= 0) {
            cout << "ERROR: Ya existe una paleta con el modelo '" << obj.getModelo() << "'." << endl;
            return 0;
        }

        FILE* p = fopen(nombre, "ab");
        if (p == nullptr) return -1;

        // ---- Escribir nueva paleta al final del archivo
        escribio = fwrite(&obj, tamanioRegistro, 1, p);
        fclose(p);
    }

    return escribio;
}

// ---- Método para buscar una paleta por modelo y devolver su posición en archivo
int ArchivoPaletas::buscarPaleta(const char* modeloBuscado) {
    Paleta obj;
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
Paleta ArchivoPaletas::leerRegistro(int pos) {
    Paleta obj;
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
int ArchivoPaletas::modificarRegistro(Paleta reg, int pos) {
    FILE* p = fopen(nombre, "rb+");
    if (p == nullptr) return -1;

    // ---- Posicionar y sobrescribir registro
    fseek(p, pos * tamanioRegistro, SEEK_SET);
    int r = fwrite(&reg, tamanioRegistro, 1, p);
    fclose(p);
    return r;
}

// ---- Método para dar de alta lógica una paleta (marcar como disponible)
bool ArchivoPaletas::altaLogica(const char* modelo) {
    int pos = buscarPaleta(modelo);
    if (pos == -1) return false;

    Paleta reg = leerRegistro(pos);
    reg.setDisponible(true);
    return modificarRegistro(reg, pos);
}

// ---- Método para listar todas las paletas disponibles en archivo
bool ArchivoPaletas::listarPaletas() {
    Paleta obj;
    FILE* p = fopen(nombre, "rb");
    if (p == nullptr) return false;

    // ---- Leer y mostrar cada registro del archivo
    while (fread(&obj, tamanioRegistro, 1, p) == 1) {
        obj.Mostrar();
    }

    fclose(p);
    return true;
}

// ---- Método para listar las paletas no disponibles (baja lógica)
bool ArchivoPaletas::listarNoDisponibles() {
    Paleta obj;
    FILE* p = fopen(nombre, "rb");
    if (p == nullptr) return false;

    // ---- Leer registros y mostrar solo las que no estén disponibles
    while (fread(&obj, tamanioRegistro, 1, p) == 1) {
        if (!obj.getDisponible()) {
            obj.Mostrar();
        }
    }

    fclose(p);
    return true;
}

// ---- Método para contar la cantidad total de registros en el archivo
int ArchivoPaletas::contarRegistros() {
    FILE* p = fopen(nombre, "rb");
    if (p == nullptr) return -1;

    // ---- Posicionar al final y obtener tamaño para calcular cantidad
    fseek(p, 0, SEEK_END);
    int tam = ftell(p);
    fclose(p);
    return tam / tamanioRegistro;
}

// ---- Método para marcar una paleta como disponible para alquiler
bool ArchivoPaletas::marcarComoDisponibleAlquiler(const char* modelo) {
    int pos = buscarPaleta(modelo);
    if (pos == -1) return false;

    Paleta reg = leerRegistro(pos);
    reg.setDisponibleAlquiler(true);
    return modificarRegistro(reg, pos);
}

// ---- Método para listar las paletas no disponibles para alquiler
bool ArchivoPaletas::listarNoDisponiblesAlquiler() {
    Paleta obj;
    FILE* p = fopen(nombre, "rb");
    if (p == nullptr) return false;

    bool hay = false;
    // ---- Mostrar solo paletas cuyo flag de disponibilidad para alquiler sea falso
    while (fread(&obj, tamanioRegistro, 1, p) == 1) {
        if (!obj.getDisponibleAlquiler()) {
            obj.Mostrar();
            hay = true;
        }
    }

    fclose(p);
    return hay;
}
