#ifndef PELOTA_H
#define PELOTA_H

#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QRectF>
#include "fisicabola.h"



class Pelota
{
private:
    QGraphicsScene *escena;
    QGraphicsPixmapItem *item;        
    double vx;
    double vy;
    double velocidad;                 
    double velocidadBase;             
    int skin;                         

    void fijarDireccion(double gradosDesdeVertical);

public:
    Pelota *siguiente;                
    int id;                           

    explicit Pelota(QGraphicsScene *escena);
    ~Pelota();
    Pelota(const Pelota&) = delete;
    Pelota& operator=(const Pelota&) = delete;

    
    void setSkin(int indice);
    int getSkin() const { return skin; }

    void reiniciar(double x, double y);   
    void lanzar(double x, double y, double gradosDesdeVertical);  
    void mover();                         

    
    bool rebotarParedes(bool *reboto = nullptr);                
    bool rebotarContraRect(const QRectF &obstaculo);  
    bool rebotarConPaleta(const QRectF &paleta);      

    
    void setVelocidad(double nuevaVelocidad);
    double getVelocidad() const { return velocidad; }
    void setVelocidadBase(double nuevaBase) { velocidadBase = nuevaBase; }

    QRectF rect() const;

    
    BolaDatos datos() const;
    void aplicarDatos(const BolaDatos &d);
};

#endif 
