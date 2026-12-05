#ifndef FISICABOLA_H
#define FISICABOLA_H

#include <QRectF>

// Datos puros de una pelota (sin nada grafico). Se pueden copiar entre hilos.
struct BolaDatos {
    double x = 0.0;
    double y = 0.0;
    double vx = 0.0;
    double vy = 0.0;
    double velocidad = 0.0;
    int id = 0;               // identifica a cada pelota extra
};

// Toda la fisica vectorial de la pelota, en UN solo lugar.
// La usan la clase Pelota (hilo principal) y TrabajadorFisicas (hilo secundario).
namespace FisicaBola {
    QRectF rect(const BolaDatos &b);
    void fijarDireccion(BolaDatos &b, double gradosDesdeVertical);   // 0 grados = hacia arriba
    void mover(BolaDatos &b);                                        // posicion += vector velocidad
    bool rebotarParedes(BolaDatos &b, bool *reboto = nullptr);                               // true = cayo por abajo
    bool rebotarContraRect(BolaDatos &b, const QRectF &obstaculo);   // ladrillos
    bool rebotarConPaleta(BolaDatos &b, const QRectF &paleta);       // angulo segun punto de impacto
}

#endif // FISICABOLA_H
