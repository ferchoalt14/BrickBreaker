#ifndef USUARIO_H
#define USUARIO_H

#include <QString>
#include "configjuego.h"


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
    int esquemaControles;       // Config::ESQUEMA_FLECHAS o ESQUEMA_WASD
    int mejorPuntaje[Config::TOTAL_NIVELES];    // mejor puntaje por nivel (0 = sin registro)
    int mejorTiempoS[Config::TOTAL_NIVELES];    // mejor tiempo por nivel en segundos (0 = sin registro)
    int mejoresEstrellas[Config::TOTAL_NIVELES]; // mejores estrellas por nivel (0 = sin registro, maximo 3)
    Usuario *siguiente;

public:
    Usuario(const QString &nombre, const QString &hashClave,
            bool historiaVista = false, int nivelesCompletados = 0,
            int euroDolares = 0);

    QString getNombre() const { return nombre; }
    void setNombre(const QString &n) { nombre = n; }
    QString getHashClave() const { return hashClave; }
    void setHashClave(const QString &h) { hashClave = h; }
    bool getHistoriaVista() const { return historiaVista; }
    void setHistoriaVista(bool v) { historiaVista = v; }
    int getNivelesCompletados() const { return nivelesCompletados; }
    void setNivelesCompletados(int n) { nivelesCompletados = n; }
    int getEuroDolares() const { return euroDolares; }
    void setEuroDolares(int e) { euroDolares = e; }
    int getEsquemaControles() const { return esquemaControles; }
    void setEsquemaControles(int e) { esquemaControles = e; }

    // Records por nivel (nivel va de 1 a Config::TOTAL_NIVELES; fuera de rango se ignora)
    int getMejorPuntaje(int nivel) const;
    int getMejorTiempoS(int nivel) const;
    void setMejorPuntaje(int nivel, int puntaje);
    void setMejorTiempoS(int nivel, int segundos);
    int getMejoresEstrellas(int nivel) const;
    void setMejoresEstrellas(int nivel, int estrellas);
    int estrellasTotales() const;   // suma de las mejores estrellas de todos los niveles
    int puntosTotales() const;      // suma de los mejores puntajes (es lo que ordena el ranking)
    int tiempoTotalS() const;       // suma de los mejores tiempos

    // Borra el progreso: niveles, EuroDolares, puntajes y tiempos. La cuenta y su clave se quedan.
    void reiniciarProgreso();

    Usuario* getSiguiente() const { return siguiente; }
    void setSiguiente(Usuario *s) { siguiente = s; }
};

#endif
