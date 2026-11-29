#ifndef RESULTADO_H
#define RESULTADO_H

#include <QString>
#include "configjuego.h"

// >>> REPISA DE DERROTAS: para una razon nueva de perder, agregarla aqui,
// en textoRazon() y llamar a MotorJuego::terminarPorDerrota(razon).
enum class RazonDerrota {
    SinVidas,
    TiempoAgotado
};

inline QString textoRazon(RazonDerrota razon)
{
    switch (razon) {
    case RazonDerrota::SinVidas:      return "Te quedaste sin vidas.";
    case RazonDerrota::TiempoAgotado: return "Se acabó el tiempo.";
    }
    return "";
}

// Segundos -> "mm:ss"
inline QString formatearTiempo(int segundos)
{
    if (segundos < 0) {
        segundos = 0;
    }
    return QString("%1:%2")
        .arg(segundos / 60, 2, 10, QChar('0'))
        .arg(segundos % 60, 2, 10, QChar('0'));
}

// Nombre del nivel (ver Config::nombreNivel)
inline QString nombreDeNivel(int nivel)
{
    return QString::fromUtf8(Config::nombreNivel(nivel));
}

// Cantidad de EuroDolares como texto para mostrar en una etiqueta.
// Si Config::EURODOLARES_USAR_ICONO es true se dibuja el icono (HTML) en vez del nombre,
// asi que la etiqueta que lo use debe estar en formato Qt::RichText.
inline QString textoEuroDolares(int cantidad)
{
    const QString numero = QString::number(cantidad);
    if (Config::EURODOLARES_USAR_ICONO) {
        return QString("<img src=\"%1\" height=\"%2\" style=\"vertical-align: middle;\"> %3")
            .arg(QString::fromUtf8(Config::EURODOLARES_ICONO_RUTA))
            .arg(Config::EURODOLARES_ICONO_ALTO)
            .arg(numero);
    }
    return QString("%1 %2").arg(numero, QString::fromUtf8(Config::EURODOLARES_NOMBRE));
}

#endif // RESULTADO_H
