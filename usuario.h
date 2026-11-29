#ifndef USUARIO_H
#define USUARIO_H

#include <QString>


// Nodo de la lista enlazada de usuarios. >>> REPISA: para guardar algo mas
// por usuario (mejor puntaje, tiempos...), agregar el campo aqui, su getter/setter,
// y una columna en GestorUsuarios::cargar() / guardar().
class Usuario
{
private:
    QString nombre;
    QString hashClave;
    bool historiaVista;
    int nivelesCompletados;     // mayor nivel superado (0 = ninguno)
    int euroDolares;            // moneda del juego (para la futura tienda de cosmeticos)
    Usuario *siguiente;

public:
    Usuario(const QString &nombre, const QString &hashClave,
            bool historiaVista = false, int nivelesCompletados = 0,
            int euroDolares = 0);

    QString getNombre() const { return nombre; }
    QString getHashClave() const { return hashClave; }
    bool getHistoriaVista() const { return historiaVista; }
    void setHistoriaVista(bool v) { historiaVista = v; }
    int getNivelesCompletados() const { return nivelesCompletados; }
    void setNivelesCompletados(int n) { nivelesCompletados = n; }
    int getEuroDolares() const { return euroDolares; }
    void setEuroDolares(int e) { euroDolares = e; }
    Usuario* getSiguiente() const { return siguiente; }
    void setSiguiente(Usuario *s) { siguiente = s; }
};

#endif
