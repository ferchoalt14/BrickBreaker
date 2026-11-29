#include "pelota.h"
#include "configjuego.h"
#include <QBrush>
#include <QColor>
#include <QPen>
#include <QRadialGradient>
#include <QtMath>

Pelota::Pelota(QGraphicsScene *nuevaEscena)
    : escena(nuevaEscena), item(nullptr), vx(0), vy(0),
      velocidad(Config::PELOTA_VELOCIDAD), velocidadBase(Config::PELOTA_VELOCIDAD),
      siguiente(nullptr), id(0)
{
    const double d = Config::PELOTA_DIAMETRO;
    item = escena->addEllipse(0, 0, d, d);

    // color de la pelota
    QRadialGradient degradado(0.35, 0.35, 0.8);
    degradado.setCoordinateMode(QGradient::ObjectBoundingMode);
    degradado.setColorAt(0.0, QColor("#ffffff"));
    degradado.setColorAt(1.0, QColor("#00bcd4"));
    item->setBrush(QBrush(degradado));
    item->setPen(QPen(QColor("#00e5ff"), 1));

    reiniciar(Config::PELOTA_INICIO_X, Config::PELOTA_INICIO_Y);
}

Pelota::~Pelota()
{
    if (item) {
        escena->removeItem(item);
        delete item;
        item = nullptr;
    }
}

// Convierte el angulo y la velocidad en el vector (vx, vy). 0 grados = hacia arriba.
void Pelota::fijarDireccion(double gradosDesdeVertical)
{
    double a = qDegreesToRadians(gradosDesdeVertical);
    vx = velocidad * qSin(a);
    vy = -velocidad * qCos(a);
}

void Pelota::reiniciar(double x, double y)
{
    velocidad = velocidadBase;
    item->setPos(x, y);
    fijarDireccion(Config::PELOTA_ANGULO_INICIAL);
}

// Sale desde (x, y) con el angulo pedido. Lo usa el power-up de multipelota.
void Pelota::lanzar(double x, double y, double gradosDesdeVertical)
{
    velocidad = velocidadBase;
    item->setPos(x, y);
    fijarDireccion(gradosDesdeVertical);
}

void Pelota::mover()
{
    item->setPos(item->x() + vx, item->y() + vy);
}

// La fisica vive en FisicaBola (fisicabola.cpp). Aqui solo se pasa y se devuelve el resultado.

// Paredes: true si cayo abajo
bool Pelota::rebotarParedes()
{
    BolaDatos d = datos();
    bool cayo = FisicaBola::rebotarParedes(d);
    aplicarDatos(d);
    return cayo;
}

bool Pelota::rebotarContraRect(const QRectF &obstaculo)
{
    BolaDatos d = datos();
    bool choco = FisicaBola::rebotarContraRect(d, obstaculo);
    aplicarDatos(d);
    return choco;
}

bool Pelota::rebotarConPaleta(const QRectF &paleta)
{
    BolaDatos d = datos();
    bool choco = FisicaBola::rebotarConPaleta(d, paleta);
    aplicarDatos(d);
    return choco;
}

BolaDatos Pelota::datos() const
{
    BolaDatos d;
    d.x = item->x();
    d.y = item->y();
    d.vx = vx;
    d.vy = vy;
    d.velocidad = velocidad;
    d.id = id;
    return d;
}

void Pelota::aplicarDatos(const BolaDatos &d)
{
    item->setPos(d.x, d.y);
    vx = d.vx;
    vy = d.vy;
    velocidad = d.velocidad;
}

void Pelota::setVelocidad(double nuevaVelocidad)
{
    double actual = qHypot(vx, vy);
    if (actual > 0) {
        vx *= nuevaVelocidad / actual;
        vy *= nuevaVelocidad / actual;
    }
    velocidad = nuevaVelocidad;
}

QRectF Pelota::rect() const
{
    return QRectF(item->x(), item->y(), Config::PELOTA_DIAMETRO, Config::PELOTA_DIAMETRO);
}
