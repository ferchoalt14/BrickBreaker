#ifndef CONFIGFISICAS_H
#define CONFIGFISICAS_H

// PANEL DE FISICAS. Unidades: pixeles por cuadro, grados y multiplicadores.
// Los valores por defecto reproducen el movimiento original (sin gravedad).
namespace FisicasConfig {
constexpr double GRAVEDAD = 0.0;           // aumento de vy por cuadro, hacia abajo
constexpr double REBOTE_PARED = 1.0;       // 1 = conserva velocidad normal del choque
constexpr double REBOTE_BLOQUE = 1.0;
constexpr double REBOTE_PALETA = 1.0;
constexpr double ANGULO_INICIAL = 25.0;
constexpr double ANGULO_MAX_PALETA = 60.0;
constexpr double ANGULO_ABANICO = 45.0;    // multipelota: limite del abanico a ambos lados
constexpr double VELOCIDAD_MINIMA = 0.5;  // evita que un rebote amortiguado detenga la bola
constexpr double VELOCIDAD_LIMITE_FISICA = 25.0; // limita gravedad y rebotes acelerados
constexpr bool REBOTAR_EN_SUELO = false; // true = no pierde vida al tocar el fondo
constexpr bool VELOCIDAD_VARIABLE = GRAVEDAD != 0.0 || REBOTE_PARED != 1.0 ||
    REBOTE_BLOQUE != 1.0 || REBOTE_PALETA != 1.0 || REBOTAR_EN_SUELO;
static_assert(REBOTE_PARED > 0 && REBOTE_BLOQUE > 0 && REBOTE_PALETA > 0, "Los rebotes deben ser positivos");
static_assert(VELOCIDAD_MINIMA > 0 && VELOCIDAD_LIMITE_FISICA >= VELOCIDAD_MINIMA, "Limites de velocidad invalidos");
static_assert(ANGULO_MAX_PALETA >= 0 && ANGULO_MAX_PALETA < 90, "El angulo de rebote debe apuntar hacia arriba");
}
#endif
