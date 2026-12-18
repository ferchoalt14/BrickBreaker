#ifndef CATALOGOPOWERUPS_H
#define CATALOGOPOWERUPS_H
#include <QString>
#include <QColor>
#include "rangocatalogo.h"

class MotorJuego;

// Agrega nuevos tipos ANTES de Cantidad. Los indices son internos al juego.
enum class TipoPowerUp { PaletaGrande, PaletaChica, Laser, Multipelota, PuntosDobles, BolaExtra, Cantidad };
constexpr int CANTIDAD_POWERUPS = static_cast<int>(TipoPowerUp::Cantidad);
struct DatosPowerUp {
    TipoPowerUp tipo = TipoPowerUp::Cantidad;
    QString letra;
    QString icono;
    QString mensaje;
    QColor color = QColor("#ffffff");
    int duracionS = 0;
    int peso = 0; // probabilidad relativa, entre los tipos disponibles
    int nivelMinimo = 1;
    int nivelMaximo = 6;
    bool modoLibre = true;
    int rachaMinima = 0;
    bool bonusMultipelota = false;
    double velocidadCaida = 3.0;
    // Efectos combinables: deja los que no uses con su valor neutro.
    double factorPaleta = 1.0;
    int multiplicadorPuntos = 1;
    int golpesLaser = 0;
    int pelotasExtra = 0;
    int bolasReserva = 0;
    bool sonidoNegativo = false;
    // Opcionales: para inventar un efecto que no exista en los campos de arriba.
    void (*alActivar)(MotorJuego &) = nullptr;
    void (*alTerminar)(MotorJuego &) = nullptr;
};
class CatalogoPowerUps {
public:
    static DatosPowerUp paletaGrande();
    static DatosPowerUp paletaChica();
    static DatosPowerUp laser();
    static DatosPowerUp multipelota();
    static DatosPowerUp puntosDobles();
    static DatosPowerUp bolaExtra();
    static RangoCatalogo<DatosPowerUp> todos();
    static bool disponible(const DatosPowerUp &d, int nivel, bool libre, int racha);
};
const DatosPowerUp& datosPowerUp(TipoPowerUp tipo);
#endif
