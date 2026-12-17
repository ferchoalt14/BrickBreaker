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
    destruir();   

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

<<<<<<< HEAD
// Los colores se editan en catalogobloques.cpp, no en esta funcion.
void Bloque::aplicarEstilo()
{
    const auto &colores = definicion().colores;
    ColoresBloque c{QColor("#aaaaaa"), QColor("#555555"), QColor("#222222")};
    if (!colores.empty()) {
        int indice = qBound(0, golpesRestantes - 1, static_cast<int>(colores.size()) - 1);
        c = colores[indice];
    }
    // Degradado vertical para dar efecto metalico
=======

void Bloque::aplicarEstilo()
{
    QColor claro, oscuro, borde;

    switch (tipo) {
    case TipoBloque::Regenerador:
        claro = QColor(golpesRestantes == Config::REGENERADOR_VIDA ? "#a6ff69" : "#48bc78");
        oscuro = QColor("#07552a");
        borde = QColor("#39ff88");
        break;
    case TipoBloque::Reforzador:
        claro = QColor(golpesRestantes > 1 ? "#55f7ff" : "#2689ad");
        oscuro = QColor("#163572");
        borde = QColor("#ffe66a");
        break;
    case TipoBloque::Normal:            
        claro = QColor("#9aa7b4");
        oscuro = QColor("#4d5963");
        borde = QColor("#262d34");
        break;
    case TipoBloque::Reforzado:         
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
    case TipoBloque::Blindado:          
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
    case TipoBloque::Explosivo:         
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
    case TipoBloque::Indestructible:    
        claro = QColor("#4a5058");
        oscuro = QColor("#1b1e23");
        borde = QColor("#00e5ff");
        break;
    }

    
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
    QLinearGradient degradado(0, 0, 0, 1);
    degradado.setCoordinateMode(QGradient::ObjectBoundingMode);
    degradado.setColorAt(0.0, c.claro);
    degradado.setColorAt(1.0, c.oscuro);

    item->setBrush(QBrush(degradado));
    item->setPen(QPen(c.borde, 1));
}

<<<<<<< HEAD
// Aplica la durabilidad definida en el catalogo.
=======

>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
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
<<<<<<< HEAD
=======
    case TipoBloque::Regenerador:
    case TipoBloque::Reforzador:
    case TipoBloque::Reforzado:
    case TipoBloque::Blindado:
    case TipoBloque::Explosivo:
        proximaRegeneracion = -1;
        --golpesRestantes;
        if (golpesRestantes <= 0) {
            destruir();
            return true;
        }
        aplicarEstilo();            
        return false;
    case TipoBloque::Indestructible:
        return false;
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
    }
    aplicarEstilo();
    return false;
}

<<<<<<< HEAD
=======

>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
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

<<<<<<< HEAD
bool Bloque::reforzar(int tope)
=======

bool Bloque::reforzar()
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6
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
