#ifndef BLOQUE_H
#define BLOQUE_H

#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QRectF>

#include "catalogobloques.h"

// Un ladrillo de la matriz. La matriz del nivel es Bloque** (punteros dobles).
class Bloque
{
private:
    QGraphicsScene *escena;
    QGraphicsRectItem *item;   // objeto grafico (se elimina al destruir el ladrillo)
    TipoBloque tipo;
    double ancho;              // tamano propio: cada nivel usa ladrillos de distinto tamano
    double alto;
    int golpesRestantes;
    bool activo;
    qint64 proximaRegeneracion = -1;

    void aplicarEstilo();      // color metalico segun tipo y dano

public:
    Bloque();
    ~Bloque();
    Bloque(const Bloque&) = delete;             // evita copiar punteros por error
    Bloque& operator=(const Bloque&) = delete;

    void crear(QGraphicsScene *escena, double x, double y, TipoBloque tipo,
               double ancho, double alto);
    void moverA(double x);     // cambia solo la X (filas moviles del nivel 3)
    bool recibirGolpe();       // devuelve true si el ladrillo se destruyo
    void regenerar(qint64 tiempoJuegoMs);
    bool reforzar(int tope);
    void destruir();           // libera SOLO este ladrillo (objeto grafico)

    bool estaActivo() const { return activo; }
    bool esDestructible() const { return definicion().destructible; }
    const DatosBloque& definicion() const { return CatalogoBloques::datos(tipo); }
    TipoBloque getTipo() const { return tipo; }
    QRectF rect() const;       // posicion y tamanio en la escena
};

#endif // BLOQUE_H
