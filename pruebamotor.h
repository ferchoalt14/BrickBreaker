#ifndef PRUEBAMOTOR_H
#define PRUEBAMOTOR_H

#include <QGraphicsView>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QFocusEvent>
#include <QLabel>
#include <QPixmap>
#include <QVariantAnimation>
#include "motorjuego.h"
#include "resultado.h"
#include "pausescreen.h"



class pruebaMotor : public QGraphicsView
{
    Q_OBJECT
private:
    MotorJuego *motor;

    QLabel *flashVida;
    QLabel *lblLluvia;
    QVariantAnimation *animacionFlash;
    unsigned int generacionPartida = 0; 
    void mostrarFlashVida();
    void limpiarFlashVida();

    QLabel *lblTimer;
    QLabel *lblVidas;
    QLabel *lblPuntos;
    QLabel *lblNivel;
    QLabel *lblInicio;         
    QLabel *lblRacha;          
    bool modoLibre;
    int racha;
    QLabel *lblDev;            
    QLabel *lblBolaDev;        
    int esquemaControles;      
    bool modoDev;
    PauseScreen *panelPausa;   
    int nivelActual;
    QPixmap fondoNivel;        
    int nivelDelFondo;         

    void cargarFondoNivel(int nivel, bool libre);   
    void manejarTecla(int tecla, bool presionada);
    void mostrarBolaDev();     
    void comenzarNivel();      
    void alternarPausa();      
    void ocultarPausa();
    QLabel* crearEtiquetaHUD(const QString &texto, int x);   

signals:
    void pausaCambiada(bool pausado);
    void salirPresionado();             
    void reiniciarPresionado();         
    void nivelGanado(int nivel, int puntos, int tiempoUsadoS, int estrellas, int bonoTiempo, int bonoVidas);
    void nivelPerdido(int nivel, RazonDerrota razon, int bloquesFaltantes, int puntos);
    void escenarioLibreCompletado(int nivel);   
    void bolaDevCambiada(int indice);           

private slots:
    void actualizarTimer(int tiempoRestante);
    void actualizarVidas(int vidas);
    void actualizarPuntos(int puntos);
    void alSalir();
    void alContinuar();
    void alReiniciar();

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void focusOutEvent(QFocusEvent *event) override;
    void drawBackground(QPainter *painter, const QRectF &rect) override;   

public:
    explicit pruebaMotor(QWidget *parent = nullptr);
    ~pruebaMotor() override;
    void iniciar(int nivel, bool libre = false, int rachaActual = 0);
    void enlazarAjustes(AjustesSonido *ajustes) { panelPausa->enlazarAjustes(ajustes); }
    void nuevaSesionLibre() { motor->nuevaSesionLibre(); }

    
    void setEsquemaControles(int esquema) { esquemaControles = esquema; }
    
    void setModoDev(bool activo);
    
    void setSkinBola(int indice);
};

#endif 
