#ifndef PALETA_H
#define PALETA_H

#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QRectF>



class Paleta
{
private:
    QGraphicsScene *escena;
    QGraphicsRectItem *item;
    bool izquierda;
    bool derecha;
    double velocidad;

    void limitarAPantalla();

public:
    explicit Paleta(QGraphicsScene *escena);
    ~Paleta();
    Paleta(const Paleta&) = delete;
    Paleta& operator=(const Paleta&) = delete;

    
    void setIzquierda(bool presionada) { izquierda = presionada; }
    void setDerecha(bool presionada) { derecha = presionada; }
    void detener();                      

    
    void actualizar();

    void centrarEn(double x);            
    void reiniciar();                    

    
    void setAncho(double ancho);
    void setVelocidad(double nuevaVelocidad) { velocidad = nuevaVelocidad; }
    double getVelocidad() const { return velocidad; }

    QRectF rect() const;
};

#endif 
