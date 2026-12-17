#include "pelota.h"
#include "configjuego.h"
#include "skinbola.h"
#include <QtMath>

Pelota::Pelota(QGraphicsScene *nuevaEscena)
    : escena(nuevaEscena), item(nullptr), vx(0), vy(0),
      velocidad(Config::PELOTA_VELOCIDAD), velocidadBase(Config::PELOTA_VELOCIDAD),
      skin(SkinBola::BASICA), siguiente(nullptr), id(0)
{
    item = escena->addPixmap(QPixmap());
    setSkin(SkinBola::BASICA);          // por defecto siempre sale la Bola Basica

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

// Cambia la imagen de la bola. La imagen (48 px, ya recortada a lo visible) se dibuja al tamano
// Config::PELOTA_DIAMETRO_VISUAL (mas grande para que se aprecie la skin), pero la caja de colision
// (rect()) sigue midiendo Config::PELOTA_DIAMETRO: la imagen se centra sobre esa caja. Por eso
// ninguna skin cambia la fisica ni se ve mas grande o mas chica que otra.
void Pelota::setSkin(int indice)
{
    if (!SkinBola::indiceValido(indice)) {
        indice = SkinBola::BASICA;
    }
    skin = indice;

    const QPixmap imagen = SkinBola::pixmapJuego(indice);
    item->setPixmap(imagen);
    item->setTransformationMode(Qt::SmoothTransformation);
    const double escala = Config::PELOTA_DIAMETRO_VISUAL / imagen.width();
    item->setScale(escala);
    // El offset va en coordenadas de la imagen (antes de la escala): corre el dibujo hacia arriba-izquierda
    // lo justo para que su centro coincida con el centro del hitbox. La posicion del item NO cambia.
    const double sobrante = (Config::PELOTA_DIAMETRO_VISUAL - Config::PELOTA_DIAMETRO) / 2.0;
    item->setOffset(-sobrante / escala, -sobrante / escala);
    item->setZValue(3);                  // por encima de los ladrillos, por debajo de los power-ups
}

// Convierte el angulo y la velocidad en el vector (vx, vy). 0 grados = hacia arriba.
void Pelota::fijarDireccion(double gradosDesdeVertical)
{
    BolaDatos d = datos();
    FisicaBola::fijarDireccion(d, gradosDesdeVertical);
    aplicarDatos(d);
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
    BolaDatos d = datos();
    FisicaBola::mover(d);
    aplicarDatos(d);
}

// La fisica vive en FisicaBola (fisicabola.cpp). Aqui solo se pasa y se devuelve el resultado.

// Paredes: true si cayo abajo
bool Pelota::rebotarParedes(bool *reboto)
{
    BolaDatos d = datos();
    bool cayo = FisicaBola::rebotarParedes(d, reboto);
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
