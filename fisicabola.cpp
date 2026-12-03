#include "fisicabola.h"
#include "configjuego.h"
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

void mover(BolaDatos &b)
{
    b.x += b.vx;
    b.y += b.vy;
}

// Paredes: refleja el vector. Devuelve true si la pelota cayo por abajo.
bool rebotarParedes(BolaDatos &b, bool *reboto)
{
    const double d = Config::PELOTA_DIAMETRO;
    if (reboto) *reboto = false;

    if (b.x <= Config::CAMPO_X_MIN) {
        if (reboto && b.vx < 0) *reboto = true;
        b.x = Config::CAMPO_X_MIN;
        b.vx = qAbs(b.vx);
    } else if (b.x + d >= Config::CAMPO_X_MAX) {
        if (reboto && b.vx > 0) *reboto = true;
        b.x = Config::CAMPO_X_MAX - d;
        b.vx = -qAbs(b.vx);
    }

    if (b.y <= 0) {
        if (reboto && b.vy < 0) *reboto = true;
        b.y = 0;
        b.vy = qAbs(b.vy);
    }

    return b.y + d >= Config::ESCENA_ALTO;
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
        if (r.center().x() < obstaculo.center().x()) {
            b.vx = -qAbs(b.vx);
            b.x = obstaculo.left() - Config::PELOTA_DIAMETRO;
        } else {
            b.vx = qAbs(b.vx);
            b.x = obstaculo.right();
        }
    } else {
        if (r.center().y() < obstaculo.center().y()) {
            b.vy = -qAbs(b.vy);
            b.y = obstaculo.top() - Config::PELOTA_DIAMETRO;
        } else {
            b.vy = qAbs(b.vy);
            b.y = obstaculo.bottom();
        }
    }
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

    fijarDireccion(b, offset * Config::PELOTA_ANGULO_MAX);
    b.y = paleta.top() - Config::PELOTA_DIAMETRO;
    return true;
}

} // namespace FisicaBola
