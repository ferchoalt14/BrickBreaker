#ifndef CATALOGOBLOQUES_H
#define CATALOGOBLOQUES_H
#include <QColor>
#include "rangocatalogo.h"

class MotorJuego;

// Cada tipo tiene una letra para los mapas de Config. Agrega los nuevos aqui.
enum class TipoBloque : char {
    Normal = 'N', Reforzado = 'R', Blindado = 'B', Indestructible = 'X',
    Regenerador = 'G', Reforzador = 'F', Explosivo = 'E'
};
struct ColoresBloque {
    QColor claro, oscuro, borde;
};
struct DatosBloque {
    TipoBloque tipo = TipoBloque::Normal;
    int vida = 1;
    bool destructible = true;
    bool admiteRefuerzo = false;
    bool laserAtraviesa = false;
    int regeneracionMs = 0;
    int radioRefuerzo = 0;
    int topeRefuerzo = 3;
    int radioExplosion = 0;
    int golpesExplosion = 0;
    int probabilidad = 0; // porcentaje por celda N en campana
    int nivelMinimo = 1;
    int nivelMaximo = 6;
    int probabilidadLibre = 0;
    int rachaMinima = 0;
    void (*alGolpear)(MotorJuego &, int fila, int columna) = nullptr;
    void (*alDestruir)(MotorJuego &, int fila, int columna) = nullptr;
    ColoresBloque colores[8] = {}; // indice 0 = 1 golpe, 1 = 2 golpes...
};
class CatalogoBloques {
public:
    static DatosBloque normal();
    static DatosBloque reforzado();
    static DatosBloque blindado();
    static DatosBloque indestructible();
    static DatosBloque regenerador();
    static DatosBloque reforzador();
    static DatosBloque explosivo();
    static RangoCatalogo<DatosBloque> todos();
    static const DatosBloque& datos(TipoBloque tipo);
    static TipoBloque desdeLetra(char letra);
    static TipoBloque elegir(char letra, int nivel, bool libre, int racha, int azar);
};
#endif
