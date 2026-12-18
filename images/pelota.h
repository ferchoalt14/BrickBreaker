#ifndef PELOTA_H
#define PELOTA_H

#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QRectF>
#include "fisicabola.h"

// La bola. Guarda su vector de velocidad (vx, vy) y sabe rebotar.
// Para multipelota: cada Pelota es independiente (tiene su propio vector).
class Pelota
{
private:
    QGraphicsScene *escena;
    QGraphicsPixmapItem *item;        // la imagen de la skin; el hitbox NO sale de ella (ver rect())
    double vx;
    double vy;
    double velocidad;                 // magnitud del vector (pixeles por cuadro)
    double velocidadBase;             // velocidad con la que sale tras cada reinicio (la fija el nivel)
    int skin;                         // indice de SkinBola (0 = basica)

    void fijarDireccion(double gradosDesdeVertical);

public:
    Pelota *siguiente;                // lista enlazada de pelotas extra (multipelota)
    int id;                           // identifica a la pelota extra (el hilo de fisicas responde por id)

    explicit Pelota(QGraphicsScene *escena);
    ~Pelota();
    Pelota(const Pelota&) = delete;
    Pelota& operator=(const Pelota&) = delete;

    // Apariencia (skin). Solo cambia la imagen: el tamano, el hitbox y la fisica son los mismos para todas.
    void setSkin(int indice);
    int getSkin() const { return skin; }

    void reiniciar(double x, double y);   // posicion inicial y direccion de salida
    void lanzar(double x, double y, double gradosDesdeVertical);  // posicion y angulo propios (multipelota)
    void mover();                         // suma el vector de velocidad a la posicion

    // Rebotes (devuelven true si hubo choque)
    bool rebotarParedes(bool *reboto = nullptr);                // true = la pelota cayo por abajo
    bool rebotarContraRect(const QRectF &obstaculo);  // ladrillos
    bool rebotarConPaleta(const QRectF &paleta);      // angulo segun punto de impacto

    // >>> EXTENSION: velocidad extra y aceleracion progresiva (nivel 3)
    void setVelocidad(double nuevaVelocidad);
    double getVelocidad() const { return velocidad; }
    void setVelocidadBase(double nuevaBase) { velocidadBase = nuevaBase; }

    QRectF rect() const;

    // Copia de los datos puros (para el hilo de fisicas) y vuelta a aplicarlos
    BolaDatos datos() const;
    void aplicarDatos(const BolaDatos &d);
};

#endif // PELOTA_H
