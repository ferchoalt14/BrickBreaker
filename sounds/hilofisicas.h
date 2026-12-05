#ifndef HILOFISICAS_H
#define HILOFISICAS_H

#include <QObject>
#include <QMetaType>
#include <QRectF>
#include "fisicabola.h"
#include "configjuego.h"

// ============================================================
//  HILO DE FISICAS (QThread) para el modo Multipelota
//
//  Idea: el hilo secundario NUNCA toca la escena grafica. Recibe una "foto"
//  (EntradaFisica) con las pelotas, la paleta y los ladrillos, calcula las
//  trayectorias y colisiones, y devuelve el resultado (SalidaFisica) con una
//  senal. El hilo principal (MotorJuego) es el unico que mueve objetos en
//  pantalla y aplica los golpes. Como cada mensaje es una COPIA, no se comparte
//  memoria entre hilos y no hacen falta mutex.
// ============================================================

constexpr int MAX_BOLAS_HILO   = 8;
constexpr int MAX_BLOQUES_HILO = Config::MAX_FILAS * Config::MAX_COLUMNAS;

struct EntradaFisica {
    int numBolas = 0;
    BolaDatos bolas[MAX_BOLAS_HILO];
    QRectF paleta;
    int numBloques = 0;                       // indice = fila * COLUMNAS + columna
    bool bloqueActivo[MAX_BLOQUES_HILO];
    QRectF bloque[MAX_BLOQUES_HILO];
};

struct SalidaFisica {
    int numBolas = 0;
    BolaDatos bolas[MAX_BOLAS_HILO];
    bool reboto[MAX_BOLAS_HILO];              // pared o paleta, sonido en hilo principal
    bool cayo[MAX_BOLAS_HILO];                // true = la pelota cayo por abajo
    int bloqueGolpeado[MAX_BOLAS_HILO];       // indice del ladrillo golpeado, o -1
};

Q_DECLARE_METATYPE(EntradaFisica)
Q_DECLARE_METATYPE(SalidaFisica)

class TrabajadorFisicas : public QObject
{
    Q_OBJECT
public:
    explicit TrabajadorFisicas(QObject *padre = nullptr);

public slots:
    void calcular(EntradaFisica entrada);     // corre en el hilo secundario

signals:
    void calculado(SalidaFisica salida);      // llega al hilo principal
};

#endif // HILOFISICAS_H
