#include "bloque.h"
#include "configjuego.h"
#include <QBrush>
#include <QColor>
#include <QLinearGradient>
#include <QPen>

Bloque::Bloque()
    : escena(nullptr), item(nullptr), tipo(TipoBloque::Normal),
      ancho(0), alto(0), golpesRestantes(0), activo(false)
{
}

Bloque::~Bloque()
{
    destruir();
}

void Bloque::crear(QGraphicsScene *nuevaEscena, double x, double y, TipoBloque nuevoTipo,
                   double nuevoAncho, double nuevoAlto)
{
    destruir();   // por si la celda ya tenia un ladrillo

    escena = nuevaEscena;
    tipo = nuevoTipo;
    ancho = nuevoAncho;
    alto = nuevoAlto;
    proximaRegeneracion = -1;
    golpesRestantes = qMax(1, definicion().vida);

    item = escena->addRect(0, 0, ancho, alto);
    item->setPos(x, y);
    activo = true;
    aplicarEstilo();
}

// Los colores se editan en catalogobloques.cpp, no en esta funcion.
void Bloque::aplicarEstilo()
{
    const auto &colores = definicion().colores;
    ColoresBloque c{QColor("#aaaaaa"), QColor("#555555"), QColor("#222222")};
    int indice = qBound(0, golpesRestantes - 1, int(sizeof(colores) / sizeof(colores[0])) - 1);
    while (indice >= 0 && !colores[indice].claro.isValid()) { --indice; }
    if (indice >= 0) { c = colores[indice]; }
    // Sin colores configurados, conserva el gris de respaldo.
    // Degradado vertical para dar efecto metalico
    QLinearGradient degradado(0, 0, 0, 1);
    degradado.setCoordinateMode(QGradient::ObjectBoundingMode);
    degradado.setColorAt(0.0, c.claro);
    degradado.setColorAt(1.0, c.oscuro);

    item->setBrush(QBrush(degradado));
    item->setPen(QPen(c.borde, 1));
}

// Aplica la durabilidad definida en el catalogo.
bool Bloque::recibirGolpe()
{
    if (!activo) {
        return false;
    }

    if (!esDestructible()) { return false; }
    proximaRegeneracion = -1;
    --golpesRestantes;
    if (golpesRestantes <= 0) {
        destruir();
        return true;
    }
    aplicarEstilo();
    return false;
}

void Bloque::regenerar(qint64 tiempoJuegoMs)
{
    const auto &d = definicion();
    if (!activo || d.regeneracionMs <= 0 || golpesRestantes >= d.vida) { return; }
    if (proximaRegeneracion < 0) { proximaRegeneracion = tiempoJuegoMs + d.regeneracionMs; }
    if (tiempoJuegoMs < proximaRegeneracion) { return; }
    ++golpesRestantes;
    proximaRegeneracion = tiempoJuegoMs + d.regeneracionMs;
    aplicarEstilo();
}

bool Bloque::reforzar(int tope)
{
    if (!activo || !esDestructible() || !definicion().admiteRefuerzo || golpesRestantes >= tope) { return false; }
    ++golpesRestantes;
    // Los tres bloques tradicionales conservan su transicion de color y tipo.
    if (tipo == TipoBloque::Normal || tipo == TipoBloque::Reforzado || tipo == TipoBloque::Blindado) {
        if (golpesRestantes >= 3) { tipo = TipoBloque::Blindado; }
        else { tipo = TipoBloque::Reforzado; }
    }
    aplicarEstilo();
    return true;
}

void Bloque::destruir()
{
    if (item) {
        escena->removeItem(item);
        delete item;
        item = nullptr;
    }
    activo = false;
}

void Bloque::moverA(double x)
{
    if (item) {
        item->setX(x);
    }
}

QRectF Bloque::rect() const
{
    if (!item) {
        return QRectF();
    }
    return QRectF(item->x(), item->y(), ancho, alto);
}
