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
    switch (tipo) {
    case TipoBloque::Reforzado: golpesRestantes = 2; break;
    case TipoBloque::Blindado:  golpesRestantes = 3; break;
    case TipoBloque::Explosivo: golpesRestantes = 2; break;
    default:                    golpesRestantes = 1; break;
    }

    item = escena->addRect(0, 0, ancho, alto);
    item->setPos(x, y);
    activo = true;
    aplicarEstilo();
}

// >>> EXTENSION: aqui se cambian los colores de cada tipo de ladrillo.
void Bloque::aplicarEstilo()
{
    QColor claro, oscuro, borde;

    switch (tipo) {
    case TipoBloque::Normal:            // acero gris
        claro = QColor("#9aa7b4");
        oscuro = QColor("#4d5963");
        borde = QColor("#262d34");
        break;
    case TipoBloque::Reforzado:         // azul acero; naranja oxidado cuando ya esta daniado
        if (golpesRestantes >= 2) {
            claro = QColor("#6f9bc4");
            oscuro = QColor("#2f4f6e");
            borde = QColor("#16293b");
        } else {
            claro = QColor("#d08a4a");
            oscuro = QColor("#7a3f1b");
            borde = QColor("#3d1d0a");
        }
        break;
    case TipoBloque::Blindado:          // morado (3 golpes) -> azul acero (2) -> naranja oxidado (1)
        if (golpesRestantes >= 3) {
            claro = QColor("#9a86d6");
            oscuro = QColor("#3f2f75");
            borde = QColor("#1f1640");
        } else if (golpesRestantes == 2) {
            claro = QColor("#6f9bc4");
            oscuro = QColor("#2f4f6e");
            borde = QColor("#16293b");
        } else {
            claro = QColor("#d08a4a");
            oscuro = QColor("#7a3f1b");
            borde = QColor("#3d1d0a");
        }
        break;
    case TipoBloque::Explosivo:         // rojo con borde dorado; amarillo incandescente al estar a punto de estallar
        if (golpesRestantes >= 2) {
            claro = QColor("#ff5a4a");
            oscuro = QColor("#8f1a14");
            borde = QColor("#ffb02e");
        } else {
            claro = QColor("#fff07a");
            oscuro = QColor("#e8590c");
            borde = QColor("#ffffff");
        }
        break;
    case TipoBloque::Indestructible:    // titanio oscuro con borde neon
        claro = QColor("#4a5058");
        oscuro = QColor("#1b1e23");
        borde = QColor("#00e5ff");
        break;
    }

    // Degradado vertical para dar efecto metalico
    QLinearGradient degradado(0, 0, 0, 1);
    degradado.setCoordinateMode(QGradient::ObjectBoundingMode);
    degradado.setColorAt(0.0, claro);
    degradado.setColorAt(1.0, oscuro);

    item->setBrush(QBrush(degradado));
    item->setPen(QPen(borde, 1));
}

// >>> EXTENSION: aqui se define que le pasa al ladrillo cuando la pelota lo golpea.
bool Bloque::recibirGolpe()
{
    if (!activo) {
        return false;
    }

    switch (tipo) {
    case TipoBloque::Normal:
        destruir();
        return true;
    case TipoBloque::Reforzado:
    case TipoBloque::Blindado:
    case TipoBloque::Explosivo:
        --golpesRestantes;
        if (golpesRestantes <= 0) {
            destruir();
            return true;
        }
        aplicarEstilo();            // cambia de color por el dano
        return false;
    case TipoBloque::Indestructible:
        return false;
    }
    return false;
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
