#include <iostream>
using namespace std;

#include "ArchivoAlquilerCancha.h"
#include "FuncionesMenuAlquilerCancha.h"
#include "ArchivoCanchas.h"

// ---- Función para registrar un nuevo alquiler de cancha
// ---- Carga las canchas disponibles para alquiler, pide datos y guarda el alquiler
void registrarAlquilerCancha() {
    ArchivoCanchas archiCanchas;
    ArchivoAlquilerCancha archiAlquiler;

    int cantidad = archiCanchas.contarRegistros();
    if (cantidad <= 0) {
        cout << "No hay canchas cargadas en el sistema." << endl;
        return;
    }

    Cancha* lista = new Cancha[cantidad];
    int j = 0;

    // ---- Filtra las canchas disponibles para alquiler
    for (int i = 0; i < cantidad; ++i) {
        Cancha c = archiCanchas.leerRegistro(i);
        if (c.getDisponible() && c.getDisponibleAlquiler()) {
            lista[j++] = c;
        }
    }

    if (j == 0) {
        cout << "No hay canchas disponibles para alquilar." << endl;
        delete[] lista;
        return;
    }

    archiAlquiler.agregarRegistroInteractivo(lista, j);
    delete[] lista;
}

// ---- Función para listar todos los alquileres de canchas registrados en el sistema
void listarAlquileresCancha() {
    ArchivoAlquilerCancha archi;
    archi.listarTodos();
}

// ---- Función para listar alquileres filtrados por DNI de cliente
void listarAlquileresPorCliente() {
    int dni;
    cout << "Ingrese el DNI del cliente: ";
    cin >> dni;

    ArchivoAlquilerCancha archi;
    archi.listarPorDni(dni);
}

// ---- Función para mostrar la cancha más alquilada en un mes determinado
void canchaMasAlquiladaPorMes() {
    int mes;
    cout << "Ingrese el mes (1 a 12): ";
    cin >> mes;

    if (mes < 1 || mes > 12) {
        cout << "Mes inválido." << endl;
        return;
    }

    ArchivoAlquilerCancha archi;
    int cantidad = 0;
    int nroCancha = archi.canchaMasAlquiladaEnMes(mes, cantidad);

    if (nroCancha == -1 || cantidad == 0) {
        cout << "No se registraron alquileres en el mes indicado.\n";
        system("pause");
        system("cls");
    } else {
        cout << "La cancha mas alquilada en el mes " << mes
             << " fue la Nro. " << nroCancha
             << " con " << cantidad << " alquileres." << endl;
    }
}


// ----- Función para mostrar la cancha más alquilada en la historia total del sistema
void canchaMasAlquiladaHistorico() {
    ArchivoAlquilerCancha archivo;
    int cantidad = 0;

    // Ahora usamos el método que devuelve también la cantidad de alquileres
    int nroCancha = archivo.canchaMasAlquiladaTotal(cantidad);

    if (nroCancha == -1 || cantidad == 0) {
        cout << "No se encontraron alquileres.\n";
    } else {
        cout << "La cancha mas alquilada historicamente es la Nro. "
             << nroCancha << " con " << cantidad << " alquileres." << endl;
    }
}


// Función para mostrar la cancha más alquilada en una fecha específica
void canchaMasAlquiladaPorDia() {
    Fecha fechaBuscada;
    fechaBuscada.Cargar();

    ArchivoAlquilerCancha archi;
    int cancha = archi.canchaMasAlquiladaEnFecha(fechaBuscada);

    if (cancha == -1) {
        std::cout << "No hubo alquileres en la fecha indicada.\n";
    } else {
        std::cout << "La cancha mas alquilada el " << fechaBuscada.toString()
                  << " fue la Nro. " << cancha << ".\n";
    }

    system("pause");
    system("cls");
}

// ----- Función para liberar una cancha que estaba en uso (la marca como disponible para alquiler)
// ----- Muestra las canchas en uso y permite elegir cuál liberar
void liberarCancha() {
    ArchivoCanchas archivo;

    cout << "\n--- CANCHAS EN USO ---\n";
    bool hay = archivo.listarNoDisponiblesAlquiler();

    if (!hay) {
        cout << "No hay canchas en uso.\n";
        return;
    }

    int nroCancha;
    bool entradaValida = false;

    do {
        cout << "\nIngrese el numero de la cancha que desea liberar (1 a 15, 0 para volver): ";
        cin >> nroCancha;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Entrada invalida. Ingrese un numero entero.\n";
        } else if (nroCancha == 0) {
            return;
        } else if (nroCancha < 1 || nroCancha > 15) {
            cout << "Numero fuera de rango. Debe estar entre 1 y 15, o 0 para volver.\n";
        } else if (!archivo.estaEnUso(nroCancha)) {
            cout << "La cancha Nro. " << nroCancha << " no esta en uso o no existe.\n";
        } else {
            entradaValida = true;
        }

    } while (!entradaValida);

    bool resultado = archivo.marcarCanchaComoDisponible(nroCancha);

    if (resultado) {
        cout << "La cancha Nro. " << nroCancha << " ahora esta disponible para alquiler.\n";
    } else {
        cout << "No se pudo liberar la cancha. Verifique si el numero es correcto o si ya esta disponible.\n";
    }
}

