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
    setSkin(SkinBola::BASICA);          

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
    
    
    const double sobrante = (Config::PELOTA_DIAMETRO_VISUAL - Config::PELOTA_DIAMETRO) / 2.0;
    item->setOffset(-sobrante / escala, -sobrante / escala);
    item->setZValue(3);                  
}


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
