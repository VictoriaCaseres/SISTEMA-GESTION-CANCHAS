#include "ArchivoCanchas.h"

// ---- Metodo que agrega un registro de cancha al archivo
int ArchivoCanchas::agregarRegistro(Cancha reg) {
    FILE* p = fopen(nombre, "ab");
    if (p == nullptr) return -1;

    int r = fwrite(&reg, tamanioRegistro, 1, p);
    fclose(p);

    return r;
}

// ---- Metodo para agregar un registro de cancha de forma interactiva
int ArchivoCanchas::agregarRegistro() {
    Cancha obj;
    int escribio = 0;

    // ---- Si se carga correctamente la cancha
    if (obj.Cargar()) {
        // ---- Verificar que no exista cancha con el mismo numero
        if (buscarCancha(obj.getNumeroCancha()) >= 0) {
            cout << "ERROR: Ya existe una cancha con el numero " << obj.getNumeroCancha() << "." << endl;
            return 0;
        }

        FILE* p = fopen(nombre, "ab");
        if (p == nullptr) return -1;

        escribio = fwrite(&obj, tamanioRegistro, 1, p);
        fclose(p);
    }

    return escribio;
}

// ---- Metodo que busca la posicion de una cancha por su numero
int ArchivoCanchas::buscarCancha(int numeroCancha) {
    Cancha obj;
    FILE* p = fopen(nombre, "rb");
    if (p == nullptr) return -2;

    int pos = 0;
    // ---- Leer registro por registro para buscar el numero
    while (fread(&obj, tamanioRegistro, 1, p) == 1) {
        if (obj.getNumeroCancha() == numeroCancha) {
            fclose(p);
            return pos;
        }
        pos++;
    }

    fclose(p);
    return -1;  // ---- No encontro la cancha
}

// ---- Metodo que lee un registro de cancha en una posicion especifica
Cancha ArchivoCanchas::leerRegistro(int pos) {
    Cancha obj;
    FILE* p = fopen(nombre, "rb");
    obj.setNumeroCancha(-1);  // ---- Valor por defecto si no se puede leer
    if (p == nullptr) return obj;

    fseek(p, pos * tamanioRegistro, SEEK_SET);
    fread(&obj, tamanioRegistro, 1, p);
    fclose(p);

    return obj;
}

// ---- Metodo que modifica un registro en una posicion especifica
int ArchivoCanchas::modificarRegistro(Cancha reg, int pos) {
    FILE* p = fopen(nombre, "rb+");
    if (p == nullptr) return -1;

    fseek(p, pos * tamanioRegistro, SEEK_SET);
    int r = fwrite(&reg, tamanioRegistro, 1, p);
    fclose(p);

    return r;
}

// ---- Metodo para hacer una baja logica (marcar cancha como no disponible)
bool ArchivoCanchas::bajaLogica(int numeroCancha) {
    int pos = buscarCancha(numeroCancha);
    if (pos == -1) return false;

    Cancha reg = leerRegistro(pos);
    reg.setDisponible(false);
    return modificarRegistro(reg, pos);
}

// ---- Metodo para hacer un alta logica (marcar cancha como disponible)
bool ArchivoCanchas::altaLogica(int numeroCancha) {
    int pos = buscarCancha(numeroCancha);
    if (pos == -1) return false;

    Cancha reg = leerRegistro(pos);
    reg.setDisponible(true);
    return modificarRegistro(reg, pos);
}

// ---- Metodo para listar todas las canchas disponibles
bool ArchivoCanchas::listarCanchas() {
    Cancha obj;
    FILE* p = fopen(nombre, "rb");
    if (p == nullptr) return false;

    // ---- Mostrar solo las canchas que estan disponibles
    while (fread(&obj, tamanioRegistro, 1, p) == 1) {
        if (obj.getDisponible()) {
            obj.Mostrar();
        }
    }

    fclose(p);
    return true;
}

// ---- Metodo para listar canchas que no estan disponibles
bool ArchivoCanchas::listarNoDisponibles() {
    Cancha obj;
    FILE* p = fopen(nombre, "rb");
    if (p == nullptr) return false;

    // ---- Mostrar solo las canchas que no estan disponibles
    while (fread(&obj, tamanioRegistro, 1, p) == 1) {
        if (!obj.getDisponible()) {
            obj.Mostrar();
        }
    }

    fclose(p);
    return true;
}

// ---- Metodo para listar canchas que no estan disponibles para alquiler
bool ArchivoCanchas::listarNoDisponiblesAlquiler() {
    Cancha obj;
    FILE* p = fopen(nombre, "rb");
    if (p == nullptr) return false;

    bool hayNoDisponibles = false;

    // ---- Mostrar canchas con disponibilidad de alquiler desactivada
    while (fread(&obj, sizeof(Cancha), 1, p) == 1) {
        if (!obj.getDisponibleAlquiler()) {
            obj.Mostrar();
            hayNoDisponibles = true;
        }
    }

    fclose(p);
    return hayNoDisponibles;
}

// ---- Metodo para contar la cantidad de registros en el archivo
int ArchivoCanchas::contarRegistros() {
    FILE* p = fopen(nombre, "rb");
    if (p == nullptr) return -1;

    fseek(p, 0, SEEK_END);
    int tam = ftell(p);
    fclose(p);

    return tam / tamanioRegistro;
}

// ---- Metodo para marcar una cancha como disponible para alquiler
bool ArchivoCanchas::marcarCanchaComoDisponible(int numeroCancha) {
    int cantidad = contarRegistros();

    // ---- Buscar cancha por numero y actualizar su disponibilidad para alquiler
    for (int i = 0; i < cantidad; ++i) {
        Cancha c = leerRegistro(i);
        if (c.getNumeroCancha() == numeroCancha) {
            c.setDisponibleAlquiler(true);
            return modificarRegistro(c, i);
        }
    }

    return false;  // ---- No encontro la cancha
}
// ---- Metodo que le mandamos un nro de cancha y nos devuelve si esta en uso o no
bool ArchivoCanchas::estaEnUso(int nroCancha) {
    Cancha cancha;
    FILE* p = fopen("canchas.dat", "rb");
    if (p == nullptr) return false;

    while (fread(&cancha, sizeof(Cancha), 1, p)) {
        if (cancha.getNumeroCancha() == nroCancha && !cancha.getDisponibleAlquiler()) {
            fclose(p);
            return true;
        }
    }

    fclose(p);
    return false;
}
