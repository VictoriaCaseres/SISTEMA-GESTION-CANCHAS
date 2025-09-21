#ifndef MENUCLIENTES_H_INCLUDED
#define MENUCLIENTES_H_INCLUDED
#include "Cliente.h"
#include "ArchivoCliente.h"

void menuClientes();
void agregarCliente(ArchivoCliente& archivo);
void buscarCliente(ArchivoCliente& archivo);
void mostrarTodosLosClientes(ArchivoCliente& archivo);
void bajaLogicaCliente(ArchivoCliente& archivo);
void modificarCliente(ArchivoCliente& archivo);


#endif // MENUCLIENTES_H_INCLUDED
