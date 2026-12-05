#ifndef BLOQUE_H
#define BLOQUE_H

#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QRectF>

// Tipos de ladrillo. Para un tipo nuevo: agregarlo aqui y en
// Bloque::aplicarEstilo() y Bloque::recibirGolpe() (ambos en bloque.cpp).
enum class TipoBloque {
    Normal,          // se rompe con 1 golpe
    Reforzado,       // se rompe con 2 golpes (cambia de color al daniarse)
    Blindado,        // se rompe con 3 golpes (cambia de color en cada golpe)
    Indestructible,  // obstaculo fijo
    Regenerador,     // recupera vida mientras sigue activo
    Reforzador,      // fortalece vecinos al recibir impacto directo
    Explosivo        // 2 golpes; al romperse le da 2 golpes de dano a los ladrillos pegados a el (niveles 5 y 6)
};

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
    bool reforzar();
    void destruir();           // libera SOLO este ladrillo (objeto grafico)

    bool estaActivo() const { return activo; }
    bool esDestructible() const { return tipo != TipoBloque::Indestructible; }
    TipoBloque getTipo() const { return tipo; }
    QRectF rect() const;       // posicion y tamanio en la escena
};

#endif // BLOQUE_H
