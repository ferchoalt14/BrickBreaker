#ifndef HILOFISICAS_H
#define HILOFISICAS_H

#include <QObject>
#include <QMetaType>
#include <QRectF>
#include "fisicabola.h"
#include "configjuego.h"












constexpr int MAX_BOLAS_HILO   = 8;
constexpr int MAX_BLOQUES_HILO = Config::MAX_FILAS * Config::MAX_COLUMNAS;

struct EntradaFisica {
    int numBolas = 0;
    BolaDatos bolas[MAX_BOLAS_HILO];
    QRectF paleta;
    int numBloques = 0;                       
    bool bloqueActivo[MAX_BLOQUES_HILO];
    QRectF bloque[MAX_BLOQUES_HILO];
};

struct SalidaFisica {
    int numBolas = 0;
    BolaDatos bolas[MAX_BOLAS_HILO];
    bool reboto[MAX_BOLAS_HILO];              
    bool cayo[MAX_BOLAS_HILO];                
    int bloqueGolpeado[MAX_BOLAS_HILO];       
};

Q_DECLARE_METATYPE(EntradaFisica)
Q_DECLARE_METATYPE(SalidaFisica)

class TrabajadorFisicas : public QObject
{
    Q_OBJECT
public:
    explicit TrabajadorFisicas(QObject *padre = nullptr);

public slots:
    void calcular(EntradaFisica entrada);     

signals:
    void calculado(SalidaFisica salida);      
};

#endif 
