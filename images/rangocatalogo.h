#ifndef RANGOCATALOGO_H
#define RANGOCATALOGO_H

// Vista de solo lectura de un arreglo C++ tradicional.
// No reserva memoria ni almacena objetos: solo guarda un puntero y su longitud.
// Permite recorrer los catalogos con for sin duplicar datos ni usar contenedores.
template <typename T>
class RangoCatalogo
{
private:
    const T *inicio;
    int cantidad;

public:
    template <int N>
    RangoCatalogo(const T (&arreglo)[N]) : inicio(arreglo), cantidad(N) {}

    const T *begin() const { return inicio; }
    const T *end() const { return inicio + cantidad; }
};

#endif
