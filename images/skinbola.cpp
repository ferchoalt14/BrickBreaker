#include "skinbola.h"
#include <QImage>
#include <QPainter>
#include <QRadialGradient>
#include <QRect>
#include <QColor>

namespace SkinBola {

namespace {

struct Datos {
    const char *nombre;
    const char *ruta;
    int precio;
};

// >>> REPISA DE PRECIOS (EuroDolares). Referencia: toda la campana da 25000 (1000+2000+3000+4000+5000+10000)
// y cada victoria repetida y cada escenario del modo libre suman mas.
// La Nemesis es la reliquia mas cara de la tienda.
const Datos TABLA[TOTAL] = {
    { "Bola Básica",     ":/images/basicBall.png",     0 },
    { "Bola Bomber",     ":/images/bomberBall.png",    2000 },
    { "Bola Chainsaw",   ":/images/chainsawBall.png",  7000 },
    { "Bola Disco",      ":/images/discoBall.png",     2500 },
    { "Bola Dragón",     ":/images/dragonBall.png",    6000 },
    { "Bola Fercho",     ":/images/ferchoBall.png",    2000 },
    { "Bola Luciérnaga", ":/images/fireBall.png",      3000 },
    { "Bola Joi",        ":/images/joiBall.png",       4500 },
    { "Bola Némesis",    ":/images/nemesisBall.png",   15000 },
    { "Bola Pizza",      ":/images/pizzaBall.png",     1500 },
    { "Bola Poké",       ":/images/pokeBall.png",      1500 },
    { "Bola Robot",      ":/images/robotBall.png",     3500 },
    { "Bola Rodeo",      ":/images/rodeoBall.png",     2000 },
    { "Bola Samurái",    ":/images/samuraiBall.png",   5000 },
    { "Bola Triforce",   ":/images/triforceBall.png",  6000 },
};

// Bola de color liso (por si la imagen no existe o esta vacia)
QImage bolaDeRespaldo(int lado)
{
    QImage img(lado, lado, QImage::Format_ARGB32_Premultiplied);
    img.fill(Qt::transparent);
    QPainter p(&img);
    p.setRenderHint(QPainter::Antialiasing);
    QRadialGradient degradado(lado * 0.35, lado * 0.35, lado * 0.8);
    degradado.setColorAt(0.0, QColor("#ffffff"));
    degradado.setColorAt(1.0, QColor("#00bcd4"));
    p.setBrush(QBrush(degradado));
    p.setPen(QPen(QColor("#00e5ff"), 1));
    p.drawEllipse(QRectF(0.5, 0.5, lado - 1.0, lado - 1.0));
    return img;
}

// Carga la imagen, la recorta a su parte visible (alfa > 24) y la deja cuadrada y centrada.
QImage prepararImagen(int indice, int lado)
{
    QImage origen(QString::fromUtf8(ruta(indice)));
    if (origen.isNull()) {
        return bolaDeRespaldo(lado);
    }
    origen = origen.convertToFormat(QImage::Format_ARGB32_Premultiplied);   // premultiplicada: sin halos oscuros al achicar

    int x0 = origen.width(), y0 = origen.height(), x1 = -1, y1 = -1;
    for (int y = 0; y < origen.height(); ++y) {
        const QRgb *fila = reinterpret_cast<const QRgb *>(origen.constScanLine(y));
        for (int x = 0; x < origen.width(); ++x) {
            if (qAlpha(fila[x]) > 24) {
                if (x < x0) x0 = x;
                if (x > x1) x1 = x;
                if (y < y0) y0 = y;
                if (y > y1) y1 = y;
            }
        }
    }
    if (x1 < x0 || y1 < y0) {
        return bolaDeRespaldo(lado);                  // imagen totalmente transparente
    }

    const QImage recorte = origen.copy(QRect(x0, y0, x1 - x0 + 1, y1 - y0 + 1));
    const QImage escalado = recorte.scaled(lado, lado, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    QImage resultado(lado, lado, QImage::Format_ARGB32_Premultiplied);
    resultado.fill(Qt::transparent);
    QPainter p(&resultado);
    p.drawImage((lado - escalado.width()) / 2, (lado - escalado.height()) / 2, escalado);
    return resultado;
}

} // namespace

bool indiceValido(int indice)
{
    return indice >= 0 && indice < TOTAL;
}

const char* nombre(int indice)
{
    if (indiceValido(indice)) { return TABLA[indice].nombre; }
    return TABLA[BASICA].nombre;
}

const char* ruta(int indice)
{
    if (indiceValido(indice)) { return TABLA[indice].ruta; }
    return TABLA[BASICA].ruta;
}

int precio(int indice)
{
    if (indiceValido(indice)) { return TABLA[indice].precio; }
    return 0;
}

// Se guarda un QImage por skin (no un QPixmap estatico, que se destruiria despues de la aplicacion).
// Solo se llama desde el hilo principal (la parte grafica); el hilo de fisicas nunca toca esto.
QPixmap pixmapJuego(int indice)
{
    static QImage cache[TOTAL];
    static bool lista[TOTAL] = { false };

    if (!indiceValido(indice)) {
        indice = BASICA;
    }
    if (!lista[indice]) {
        cache[indice] = prepararImagen(indice, LADO_JUEGO);
        lista[indice] = true;
    }
    return QPixmap::fromImage(cache[indice]);
}

} // namespace SkinBola
