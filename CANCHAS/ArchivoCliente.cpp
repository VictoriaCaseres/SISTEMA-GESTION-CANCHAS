#include <iostream>
#include <locale.h>
#include "ArchivoCliente.h"
#include <cstdio>

// ---- Constructor por defecto que asigna nombre de archivo predeterminado
ArchivoCliente::ArchivoCliente() {
    _nombreArchivo = "clientes.dat";
}

// ---- Constructor con nombre de archivo personalizado
ArchivoCliente::ArchivoCliente(std::string nombreArchivo) {
    _nombreArchivo = nombreArchivo;
}

// ---- Metodo para guardar un cliente al final del archivo
bool ArchivoCliente::Guardar(Cliente cliente) {
    FILE* pArchivo = fopen(_nombreArchivo.c_str(), "ab");
    if (pArchivo == nullptr) {
        std::cout << "Error: No se pudo abrir el archivo para escritura." << std::endl;
        return false;
    }

    bool ok = fwrite(&cliente, sizeof(Cliente), 1, pArchivo);
    fclose(pArchivo);
    return ok;
}

// ---- Metodo para guardar un cliente en una posicion especifica (modificar registro)
bool ArchivoCliente::Guardar(Cliente cliente, int posicion) {
    FILE* pArchivo = fopen(_nombreArchivo.c_str(), "rb+");
    if (pArchivo == nullptr) {
        std::cout << "Error: No se pudo abrir el archivo para modificar el registro." << std::endl;
        return false;
    }

    fseek(pArchivo, sizeof(Cliente) * posicion, SEEK_SET);
    bool ok = fwrite(&cliente, sizeof(Cliente), 1, pArchivo);
    fclose(pArchivo);
    return ok;
}

// ---- Metodo para buscar la posicion de un cliente por su ID
int ArchivoCliente::Buscar(int IDCliente) {
    FILE* pArchivo = fopen(_nombreArchivo.c_str(), "rb");
    if (pArchivo == nullptr) return -1;

    Cliente cliente;
    int i = 0;
    // ---- Leer secuencialmente hasta encontrar el cliente con el ID buscado
    while (fread(&cliente, sizeof(Cliente), 1, pArchivo)) {
        if (cliente.getIdCliente() == IDCliente) {
            fclose(pArchivo);
            return i;
        }
        i++;
    }

    fclose(pArchivo);
    return -1; // ---- No se encontro el cliente
}

// ---- Metodo que indica si un cliente existe por su ID (true si existe)
bool ArchivoCliente::Existe(int IDCliente) {
    return Buscar(IDCliente) != -1;
}

// ---- Metodo para leer un cliente en una posicion especifica
Cliente ArchivoCliente::Leer(int posicion) {
    FILE* pArchivo = fopen(_nombreArchivo.c_str(), "rb");
    if (pArchivo == nullptr) {
        return Cliente();  // ---- Retorna cliente vacio si no se puede abrir archivo
    }

    Cliente cliente;
    fseek(pArchivo, sizeof(Cliente) * posicion, SEEK_SET);
    fread(&cliente, sizeof(Cliente), 1, pArchivo);
    fclose(pArchivo);
    return cliente;
}

// ---- Metodo para obtener la cantidad total de registros en el archivo
int ArchivoCliente::CantidadRegistros() {
    FILE* pArchivo = fopen(_nombreArchivo.c_str(), "rb");
    if (pArchivo == nullptr) return 0;

    fseek(pArchivo, 0, SEEK_END);
    int cantidad = ftell(pArchivo) / sizeof(Cliente);
    fclose(pArchivo);
    return cantidad;
}

// ---- Metodo para leer varios clientes de forma consecutiva al array dado
void ArchivoCliente::Leer(int cantidadRegistros, Cliente* arrayClientes) {
    FILE* pArchivo = fopen(_nombreArchivo.c_str(), "rb");
    if (pArchivo == nullptr) return;

    fread(arrayClientes, sizeof(Cliente), cantidadRegistros, pArchivo);
    fclose(pArchivo);
}

// ---- Metodo para realizar baja logica de un cliente por ID (marcar estado falso)
bool ArchivoCliente::BajaLogica(int IDCliente) {
    int posicion = Buscar(IDCliente);
    if (posicion == -1) {
        std::cout << "Error: Cliente con ID " << IDCliente << " no encontrado para dar de baja." << std::endl;
        return false;
    }

    Cliente clienteAEliminar = Leer(posicion);
    // ---- Verificar si el cliente ya esta inactivo
    if (!clienteAEliminar.getEstado()) {
        std::cout << "El cliente con ID " << IDCliente << " ya está inactivo." << std::endl;
        return false;
    }

    clienteAEliminar.setEstado(false);  // ---- Cambiar estado a inactivo
    return Guardar(clienteAEliminar, posicion);  // ---- Guardar cambio en archivo
}

// ---- Metodo para modificar un cliente existente (busca por ID y guarda cambios)
bool ArchivoCliente::Modificar(Cliente clienteModificado) {
    int posicion = Buscar(clienteModificado.getIdCliente());
    if (posicion == -1) {
        std::cout << "Error: El cliente con ID " << clienteModificado.getIdCliente() << " no fue encontrado para modificar." << std::endl;
        return false;
    }

    return Guardar(clienteModificado, posicion);
}
