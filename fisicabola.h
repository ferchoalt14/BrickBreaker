#ifndef FISICABOLA_H
#define FISICABOLA_H

#include <QRectF>


struct BolaDatos {
    double x = 0.0;
    double y = 0.0;
    double vx = 0.0;
    double vy = 0.0;
    double velocidad = 0.0;
    int id = 0;               
};



namespace FisicaBola {
    QRectF rect(const BolaDatos &b);
    void fijarDireccion(BolaDatos &b, double gradosDesdeVertical);   
    void mover(BolaDatos &b);                                        
    bool rebotarParedes(BolaDatos &b, bool *reboto = nullptr);                               
    bool rebotarContraRect(BolaDatos &b, const QRectF &obstaculo);   
    bool rebotarConPaleta(BolaDatos &b, const QRectF &paleta);       
}

#endif 
