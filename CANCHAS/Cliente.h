#ifndef CLIENTE_H_INCLUDED
#define CLIENTE_H_INCLUDED

#include <string>

class Cliente {
private:
    int _idCliente;
    char _nombre[20];
    char _apellido[20];
    int _telefono;
    char _email[50];
    bool _estado;

public:
    Cliente();
    Cliente(int idCliente, const char* nombre, const char* apellido, int telefono, const char* email, bool estado = true);

    // Setters
    void setIdCliente(int idCliente);
    void setNombre(const char* nombre);
    void setApellido(const char* apellido);
    void setTelefono(int telefono);
    void setEmail(const char* email);
    void setEstado(bool estado);

    // Getters
    int getIdCliente();
    const char* getNombre();
    const char* getApellido();
    int getTelefono();
    const char* getEmail();
    bool getEstado();

    bool cargarCliente();
    void mostrarCliente();
};

#endif // CLIENTE_H_INCLUDED
