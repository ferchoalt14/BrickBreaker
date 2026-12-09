#ifndef BLOQUE_H
#define BLOQUE_H

#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QRectF>



enum class TipoBloque {
    Normal,          
    Reforzado,       
    Blindado,        
    Indestructible,  
    Regenerador,     
    Reforzador,      
    Explosivo        
};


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
    bool reforzar();
    void destruir();           

    bool estaActivo() const { return activo; }
    bool esDestructible() const { return tipo != TipoBloque::Indestructible; }
    TipoBloque getTipo() const { return tipo; }
    QRectF rect() const;       
};

#endif 
