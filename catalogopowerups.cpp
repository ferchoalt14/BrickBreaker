#include "catalogopowerups.h"
#include "configjuego.h"
#include "motorjuego.h"

// COLOR, APARICION, DURACION Y EFECTO: todo en la funcion de cada power-up.
DatosPowerUp CatalogoPowerUps::paletaGrande()
{
    DatosPowerUp d;
    d.tipo = TipoPowerUp::PaletaGrande;
    d.letra = "G";
    d.icono = ":/images/plusPaleta.png";
    d.mensaje = QString::fromUtf8("¡Paleta grande!");
    d.color = QColor("#2ecc71");
    d.duracionS = Config::POWERUP_DURACION_S;
    d.peso = 3;
    d.nivelMinimo = 1;
    d.nivelMaximo = 6;
    d.velocidadCaida = Config::POWERUP_VELOCIDAD_CAIDA;
    d.factorPaleta = Config::PALETA_FACTOR_GRANDE;
    return d;
}
DatosPowerUp CatalogoPowerUps::paletaChica()
{
    DatosPowerUp d;
    d.tipo = TipoPowerUp::PaletaChica;
    d.letra = "P";
    d.icono = ":/images/minusPaleta.png";
    d.mensaje = QString::fromUtf8("¡Paleta chica!");
    d.color = QColor("#e67e22");
    d.duracionS = Config::POWERUP_DURACION_S;
    d.peso = 2;
    d.nivelMinimo = 1;
    d.nivelMaximo = 6;
    d.velocidadCaida = Config::POWERUP_VELOCIDAD_CAIDA;
    d.factorPaleta = Config::PALETA_FACTOR_CHICA;
    d.sonidoNegativo = true;
    return d;
}
DatosPowerUp CatalogoPowerUps::laser()
{
    DatosPowerUp d;
    d.tipo = TipoPowerUp::Laser;
    d.letra = "L";
    d.icono = ":/images/laserBall.png";
    d.mensaje = QString::fromUtf8("¡Láser activado!");
    d.color = QColor("#e74c3c");
    d.duracionS = Config::POWERUP_DURACION_S;
    d.peso = 2;
    d.nivelMinimo = 1;
    d.nivelMaximo = 6;
    d.velocidadCaida = Config::POWERUP_VELOCIDAD_CAIDA;
    d.golpesLaser = Config::LASER_GOLPES;
    return d;
}
DatosPowerUp CatalogoPowerUps::multipelota()
{
    DatosPowerUp d;
    d.tipo = TipoPowerUp::Multipelota;
    d.letra = "M";
    d.icono = ":/images/multiBall.png";
    d.mensaje = QString::fromUtf8("¡Multipelota!");
    d.color = QColor("#3498db");
    d.duracionS = Config::POWERUP_DURACION_S;
    d.peso = 2;
    d.nivelMinimo = 1;
    d.nivelMaximo = 6;
    d.velocidadCaida = Config::POWERUP_VELOCIDAD_CAIDA;
    d.bonusMultipelota = true;
    d.pelotasExtra = Config::MULTIPELOTA_EXTRAS;
    return d;
}
DatosPowerUp CatalogoPowerUps::puntosDobles()
{
    DatosPowerUp d;
    d.tipo = TipoPowerUp::PuntosDobles;
    d.letra = "x2";
    d.icono = ":/images/doublePts.png";
    d.mensaje = QString::fromUtf8("¡Puntos dobles!");
    d.color = QColor("#9b59b6");
    d.duracionS = Config::POWERUP_DURACION_S;
    d.peso = 2;
    d.nivelMinimo = 1;
    d.nivelMaximo = 6;
    d.velocidadCaida = Config::POWERUP_VELOCIDAD_CAIDA;
    d.multiplicadorPuntos = Config::MULTIPLICADOR_PUNTOS;
    return d;
}
DatosPowerUp CatalogoPowerUps::bolaExtra()
{
    DatosPowerUp d;
    d.tipo = TipoPowerUp::BolaExtra;
    d.letra = "+1";
    d.icono = ":/images/plusBall.png";
    d.mensaje = QString::fromUtf8("¡Bola extra! +1");
    d.color = QColor("#f1c40f");
    d.duracionS = 0;
    d.peso = 1;
    d.nivelMinimo = 1;
    d.nivelMaximo = 6;
    d.velocidadCaida = Config::POWERUP_VELOCIDAD_CAIDA;
    d.bolasReserva = 1;
    return d;
}
const std::vector<DatosPowerUp>& CatalogoPowerUps::todos()
{
    // Agrega la llamada de tu nueva funcion aqui.
    static const std::vector<DatosPowerUp> lista = {paletaGrande(), paletaChica(), laser(),
        multipelota(), puntosDobles(), bolaExtra()};
    return lista;
}
const DatosPowerUp& datosPowerUp(TipoPowerUp tipo)
{
    for (const auto &d : CatalogoPowerUps::todos()) {
        if (d.tipo == tipo) { return d; }
    }
    static const DatosPowerUp vacio;
    return vacio;
}
bool CatalogoPowerUps::disponible(const DatosPowerUp &d, int nivel, bool libre, int racha)
{
    if (libre) { return d.modoLibre && racha >= d.rachaMinima; }
    return nivel >= d.nivelMinimo && nivel <= d.nivelMaximo;
}
