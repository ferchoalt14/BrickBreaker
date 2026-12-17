#ifndef BLOQUE_H
#define BLOQUE_H

#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QRectF>

<<<<<<< HEAD
#include "catalogobloques.h"
=======


enum class TipoBloque {
    Normal,          
    Reforzado,       
    Blindado,        
    Indestructible,  
    Regenerador,     
    Reforzador,      
    Explosivo        
};
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6


class Bloque
{
private:
    QGraphicsScene *escena;
    QGraphicsRectItem *item;   
    TipoBloque tipo;
    double ancho;              
    double alto;
    int golpesRestantes;
    bool activo;
    qint64 proximaRegeneracion = -1;

    void aplicarEstilo();      

public:
    Bloque();
    ~Bloque();
    Bloque(const Bloque&) = delete;             
    Bloque& operator=(const Bloque&) = delete;

    void crear(QGraphicsScene *escena, double x, double y, TipoBloque tipo,
               double ancho, double alto);
    void moverA(double x);     
    bool recibirGolpe();       
    void regenerar(qint64 tiempoJuegoMs);
<<<<<<< HEAD
    bool reforzar(int tope);
    void destruir();           // libera SOLO este ladrillo (objeto grafico)
=======
    bool reforzar();
    void destruir();           
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6

    bool estaActivo() const { return activo; }
    bool esDestructible() const { return definicion().destructible; }
    const DatosBloque& definicion() const { return CatalogoBloques::datos(tipo); }
    TipoBloque getTipo() const { return tipo; }
    QRectF rect() const;       
};

#endif 
