#include "ArchivoPaletas.h"
#include "ArchivoAlquilerPaleta.h"
#include <cstdio>
#include <iostream>

using namespace std;

// ---- Metodo que agrega un registro de alquiler de paleta al archivo
int ArchivoAlquilerPaleta::agregarRegistro(AlquilerPaleta reg) {
    FILE* p = fopen(nombre, "ab");
    if (p == nullptr) return -1;

    int r = fwrite(&reg, tamanioRegistro, 1, p);
    fclose(p);

    return r;
}

// ---- Metodo que permite cargar un alquiler de forma interactiva y guardarlo
int ArchivoAlquilerPaleta::agregarRegistroInteractivo(Paleta* lista, int cantidad) {
    AlquilerPaleta reg;
    int escribio = 0;

    // ---- Si se pudo cargar correctamente el alquiler, lo guarda en el archivo
    if (reg.Cargar(lista, cantidad)) {
        FILE* p = fopen(nombre, "ab");
        if (p == nullptr) return -1;

        escribio = fwrite(&reg, tamanioRegistro, 1, p);
        fclose(p);
    }

    return escribio;
}

// ---- Metodo que lee un registro de alquiler segun su posicion en el archivo
AlquilerPaleta ArchivoAlquilerPaleta::leerRegistro(int pos) {
    AlquilerPaleta reg;
    FILE* p = fopen(nombre, "rb");
    if (p == nullptr) return reg;

    fseek(p, pos * tamanioRegistro, SEEK_SET);
    fread(&reg, tamanioRegistro, 1, p);
    fclose(p);

    return reg;
}

// ---- Metodo que cuenta la cantidad total de registros en el archivo
int ArchivoAlquilerPaleta::contarRegistros() {
    FILE* p = fopen(nombre, "rb");
    if (p == nullptr) return -1;

    fseek(p, 0, SEEK_END);
    int tam = ftell(p);
    fclose(p);

    return tam / tamanioRegistro;
}

// ---- Metodo que muestra todos los registros de alquiler guardados en el archivo
void ArchivoAlquilerPaleta::listarTodos() {
    FILE* p = fopen(nombre, "rb");
    if (p == nullptr) {
        cout << "No se pudo abrir el archivo." << endl;
        return;
    }

    AlquilerPaleta reg;
    while (fread(&reg, tamanioRegistro, 1, p) == 1) {
        reg.Mostrar();
        cout << "--------------------------\n";
    }

    fclose(p);
}
