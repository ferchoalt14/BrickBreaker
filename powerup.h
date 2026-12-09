#ifndef POWERUP_H
#define POWERUP_H

#include <QObject>
#include <QColor>
#include <QString>
#include <QRectF>
#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QGraphicsSimpleTextItem>
#include "configjuego.h"
#include "estructuras.h"









enum class TipoPowerUp {
    PaletaGrande,
    PaletaChica,
    Laser,
    Multipelota,
    PuntosDobles,
    BolaExtra,      
    Cantidad        
};

constexpr int CANTIDAD_POWERUPS = static_cast<int>(TipoPowerUp::Cantidad);

struct DatosPowerUp {
    QString letra;      
    QString icono;      
    QString mensaje;    
    QColor  color;      
    int     duracionS;  
    int     peso;       
};

inline DatosPowerUp datosPowerUp(TipoPowerUp tipo)
{
    switch (tipo) {
    case TipoPowerUp::PaletaGrande:  return DatosPowerUp{ QString("G"),  QString(":/images/plusPaleta.png"), QString::fromUtf8("¡Paleta grande!"),  QColor("#2ecc71"), Config::POWERUP_DURACION_S, 3 };
    case TipoPowerUp::PaletaChica:   return DatosPowerUp{ QString("P"),  QString(":/images/minusPaleta.png"), QString::fromUtf8("¡Paleta chica!"), QColor("#e67e22"), Config::POWERUP_DURACION_S, 2 };
    case TipoPowerUp::Laser:         return DatosPowerUp{ QString("L"),  QString(":/images/laserBall.png"),   QString::fromUtf8("¡Láser activado!"), QColor("#e74c3c"), Config::POWERUP_DURACION_S, 2 };
    case TipoPowerUp::Multipelota:   return DatosPowerUp{ QString("M"),  QString(":/images/multiBall.png"),   QString::fromUtf8("¡Multipelota!"), QColor("#3498db"), Config::POWERUP_DURACION_S, 2 };
    case TipoPowerUp::PuntosDobles:  return DatosPowerUp{ QString("x2"), QString(":/images/doublePts.png"),   QString::fromUtf8("¡Puntos dobles!"), QColor("#9b59b6"), Config::POWERUP_DURACION_S, 2 };
    case TipoPowerUp::BolaExtra:     return DatosPowerUp{ QString("+1"), QString(":/images/plusBall.png"),    QString::fromUtf8("¡Bola extra! +1"), QColor("#f1c40f"), 0, 1 };
    case TipoPowerUp::Cantidad:      break;
    }
    return DatosPowerUp{ QString("?"), QString(), QString(), QColor("#ffffff"), 0, 0 };
}


class PowerUp
{
private:
    QGraphicsScene *escena;
    QGraphicsRectItem *item;
    TipoPowerUp tipo;

public:
    PowerUp *siguiente;

    PowerUp(QGraphicsScene *escena, TipoPowerUp tipo, double centroX, double centroY);
    ~PowerUp();
    PowerUp(const PowerUp&) = delete;
    PowerUp& operator=(const PowerUp&) = delete;

    void mover();                       
    bool cayoAbajo() const;
    QRectF rect() const;
    TipoPowerUp getTipo() const { return tipo; }

    
    
    static TipoPowerUp tipoAleatorio(int pesoExtraMultipelota = 0);
};


struct EntradaEfecto {
    TipoPowerUp tipo;
    qint64 finMs;       
};




class GestorPowerUps : public QObject
{
    Q_OBJECT
private:
    struct Efecto {
        int cantidad;                   
        qint64 ultimoFinMs;             
        int segundosMostrados;
        bool conImagen;
        QGraphicsRectItem *icono;
        QGraphicsSimpleTextItem *texto; 
    };

    QGraphicsScene *escena;
    PowerUp *caida;                     
    qint64 ultimoSoltarMs;              
    int pesoExtraMultipelota;           
    QGraphicsRectItem *mensajeItem;     
    qint64 mensajeFinMs;
    Cola<EntradaEfecto> cola;           
    Efecto efectos[CANTIDAD_POWERUPS];

    void activar(TipoPowerUp tipo, qint64 ahoraMs);
    void liberarCaida();
    void crearIcono(int indice);
    void quitarIcono(int indice);
    void acomodarIconos();
    void finalizarEfecto(int indice);   
    void mostrarMensaje(TipoPowerUp tipo, qint64 ahoraMs);
    void quitarMensaje();

signals:
    
    void efectoActivado(TipoPowerUp tipo);
    void efectoTerminado(TipoPowerUp tipo);

public:
    explicit GestorPowerUps(QGraphicsScene *escena, QObject *padre = nullptr);
    ~GestorPowerUps() override;

    void intentarSoltar(const QRectF &bloqueRoto, qint64 ahoraMs);   
    void soltar(TipoPowerUp tipo, double centroX, double centroY);
    void actualizar(const QRectF &paleta, qint64 ahoraMs);  
    void terminar(TipoPowerUp tipo);                        
    bool estaActivo(TipoPowerUp tipo) const { return efectos[static_cast<int>(tipo)].cantidad > 0; }
    void reiniciar();                                       
    void setPesoExtraMultipelota(int peso) { pesoExtraMultipelota = peso; }
};

#endif 
