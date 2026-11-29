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
bool rebotarParedes(BolaDatos &b)
{
    const double d = Config::PELOTA_DIAMETRO;

    if (b.x <= Config::CAMPO_X_MIN) {
        b.x = Config::CAMPO_X_MIN;
        b.vx = qAbs(b.vx);
    } else if (b.x + d >= Config::CAMPO_X_MAX) {
        b.x = Config::CAMPO_X_MAX - d;
        b.vx = -qAbs(b.vx);
    }

    if (b.y <= 0) {
        b.y = 0;
        b.vy = qAbs(b.vy);
    }

    return b.y + d >= Config::ESCENA_ALTO;
}

// Ladrillos: invierte la componente donde hay MENOS solape (por donde entro).
bool rebotarContraRect(BolaDatos &b, const QRectF &obstaculo)
{
    QRectF r = rect(b);
    if (!r.intersects(obstaculo)) {
        return false;
    }

    double solapeX = qMin(r.right(), obstaculo.right()) - qMax(r.left(), obstaculo.left());
    double solapeY = qMin(r.bottom(), obstaculo.bottom()) - qMax(r.top(), obstaculo.top());

    if (solapeX < solapeY) {
        b.vx = (r.center().x() < obstaculo.center().x()) ? -qAbs(b.vx) : qAbs(b.vx);
    } else {
        b.vy = (r.center().y() < obstaculo.center().y()) ? -qAbs(b.vy) : qAbs(b.vy);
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
