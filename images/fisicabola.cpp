#include "fisicabola.h"
#include "configjuego.h"
#include "configfisicas.h"
#include <QtMath>

namespace FisicaBola {

QRectF rect(const BolaDatos &b)
{
    return QRectF(b.x, b.y, Config::PELOTA_DIAMETRO, Config::PELOTA_DIAMETRO);
}

// Convierte el angulo y la velocidad en el vector (vx, vy).
void fijarDireccion(BolaDatos &b, double gradosDesdeVertical)
{
    double a = qDegreesToRadians(gradosDesdeVertical);
    b.vx = b.velocidad * qSin(a);
    b.vy = -b.velocidad * qCos(a);
}

// Ajusta la magnitud del vector manteniendo su direccion.
static void limitarVelocidad(BolaDatos &b)
{
    double magnitud = qSqrt(b.vx * b.vx + b.vy * b.vy);
    if (magnitud <= 0.0) { return; }
    double nueva = qBound(FisicasConfig::VELOCIDAD_MINIMA, magnitud, FisicasConfig::VELOCIDAD_LIMITE_FISICA);
    b.vx *= nueva / magnitud;
    b.vy *= nueva / magnitud;
    b.velocidad = nueva;
}

void mover(BolaDatos &b)
{
    if (FisicasConfig::GRAVEDAD != 0.0) {
        b.vy += FisicasConfig::GRAVEDAD;
        limitarVelocidad(b);
    }
    b.x += b.vx;
    b.y += b.vy;
}

// Paredes: refleja el vector. Devuelve true si la pelota cayo por abajo.
bool rebotarParedes(BolaDatos &b, bool *reboto)
{
    const double d = Config::PELOTA_DIAMETRO;
    if (reboto) *reboto = false;

    if (b.x <= Config::CAMPO_X_MIN) {
        if (b.vx < 0) {
            if (reboto) { *reboto = true; }
            b.vx *= FisicasConfig::REBOTE_PARED;
            if (FisicasConfig::REBOTE_PARED != 1.0) { limitarVelocidad(b); }
        }
        b.x = Config::CAMPO_X_MIN;
        b.vx = qAbs(b.vx);
    } else if (b.x + d >= Config::CAMPO_X_MAX) {
        if (b.vx > 0) {
            if (reboto) { *reboto = true; }
            b.vx *= FisicasConfig::REBOTE_PARED;
            if (FisicasConfig::REBOTE_PARED != 1.0) { limitarVelocidad(b); }
        }
        b.x = Config::CAMPO_X_MAX - d;
        b.vx = -qAbs(b.vx);
    }

    if (b.y <= 0) {
        if (b.vy < 0) {
            if (reboto) { *reboto = true; }
            b.vy *= FisicasConfig::REBOTE_PARED;
            if (FisicasConfig::REBOTE_PARED != 1.0) { limitarVelocidad(b); }
        }
        b.y = 0;
        b.vy = qAbs(b.vy);
    }

    if (b.y + d >= Config::ESCENA_ALTO) {
        if (FisicasConfig::REBOTAR_EN_SUELO) {
            b.y = Config::ESCENA_ALTO - d;
            b.vy = -qAbs(b.vy) * FisicasConfig::REBOTE_PARED;
            limitarVelocidad(b);
            if (reboto) { *reboto = true; }
            return false;
        }
        return true;
    }
    return false;
}

// Ladrillos: decide por que lado entro la pelota, invierte esa componente y la SACA del ladrillo.
// (Antes solo invertia la velocidad: la pelota quedaba incrustada y, entre indestructibles, se colaba.)
bool rebotarContraRect(BolaDatos &b, const QRectF &obstaculo)
{
    QRectF r = rect(b);
    if (!r.intersects(obstaculo)) {
        return false;
    }

    // Donde estaba la pelota en el cuadro anterior: si ya no se solapaba en X, entro de costado;
    // si no se solapaba en Y, entro por arriba o por abajo.
    QRectF antes = r.translated(-b.vx, -b.vy);
    const bool separadoX = antes.right() <= obstaculo.left() || antes.left() >= obstaculo.right();
    const bool separadoY = antes.bottom() <= obstaculo.top() || antes.top() >= obstaculo.bottom();

    double solapeX = qMin(r.right(), obstaculo.right()) - qMax(r.left(), obstaculo.left());
    double solapeY = qMin(r.bottom(), obstaculo.bottom()) - qMax(r.top(), obstaculo.top());

    bool porLado;
    if (separadoX && !separadoY) {
        porLado = true;
    } else if (separadoY && !separadoX) {
        porLado = false;
    } else {
        porLado = solapeX < solapeY;         // esquina o caso dudoso: menos solape
    }

    if (porLado) {
        b.vx *= FisicasConfig::REBOTE_BLOQUE;
        if (r.center().x() < obstaculo.center().x()) {
            b.vx = -qAbs(b.vx);
            b.x = obstaculo.left() - Config::PELOTA_DIAMETRO;
        } else {
            b.vx = qAbs(b.vx);
            b.x = obstaculo.right();
        }
    } else {
        b.vy *= FisicasConfig::REBOTE_BLOQUE;
        if (r.center().y() < obstaculo.center().y()) {
            b.vy = -qAbs(b.vy);
            b.y = obstaculo.top() - Config::PELOTA_DIAMETRO;
        } else {
            b.vy = qAbs(b.vy);
            b.y = obstaculo.bottom();
        }
    }
    if (FisicasConfig::REBOTE_BLOQUE != 1.0) { limitarVelocidad(b); }
    return true;
}

// Paleta: el angulo de salida depende del punto exacto de impacto.
bool rebotarConPaleta(BolaDatos &b, const QRectF &paleta)
{
    if (b.vy <= 0) {
        return false;                       // solo cuando la pelota baja
    }
    QRectF r = rect(b);
    if (!r.intersects(paleta)) {
        return false;
    }
    if (r.center().y() > paleta.center().y()) {
        return false;                       // golpe por debajo: ya se paso la paleta
    }

    double offset = (r.center().x() - paleta.center().x()) / (paleta.width() / 2.0);
    offset = qBound(-1.0, offset, 1.0);

    b.velocidad *= FisicasConfig::REBOTE_PALETA;
    fijarDireccion(b, offset * Config::PELOTA_ANGULO_MAX);
    if (FisicasConfig::REBOTE_PALETA != 1.0) { limitarVelocidad(b); }
    b.y = paleta.top() - Config::PELOTA_DIAMETRO;
    return true;
}

} // namespace FisicaBola
