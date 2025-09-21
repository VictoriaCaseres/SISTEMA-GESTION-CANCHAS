#ifndef ARCHIVOCLIENTE_H_INCLUDED
#define ARCHIVOCLIENTE_H_INCLUDED

#pragma once
#include <string>
#include "Cliente.h"

class ArchivoCliente
{
private:
    std::string _nombreArchivo;

public:
    ArchivoCliente();
    ArchivoCliente(std::string nombreArchivo);
    bool Guardar(Cliente cliente);
    bool Guardar(Cliente cliente, int posicion);
    int Buscar(int IDCliente);
    bool Existe(int IDCliente);
    Cliente Leer(int posicion);
    int CantidadRegistros();
    void Leer(int cantidadRegistros, Cliente *arrayClientes);
    bool BajaLogica(int IDCliente);
    bool Modificar(Cliente clienteModificado);
};

#endif // ARCHIVOCLIENTE_H_INCLUDED
