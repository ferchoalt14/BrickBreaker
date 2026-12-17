#ifndef WINSCREEN_H
#define WINSCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include "estrellaswidget.h"


class WinScreen : public QWidget
{
    Q_OBJECT

public:
    explicit WinScreen(QWidget *parent = nullptr);

    
    
    void mostrarResultado(int nivel, int puntos, int tiempoUsadoS, bool haySiguiente,
                          int premioEuroDolares, int saldoEuroDolares,
                          int estrellas, int bonoTiempo, int bonoVidas);

signals:
    void siguienteNivelClicked();
    void repetirClicked();
    void mapaClicked();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void construirInterfaz();

    QPixmap fondo;
    QLabel *lblTitulo;
    QLabel *lblDatos;
    EstrellasWidget *estrellasWidget;   
    QLabel *lblDesglose;                
    QLabel *lblIconoEuro;       
    QLabel *lblPremio;          
    QLabel *lblSaldo;           

    
    QTimer *timerPremio;
    int premioObjetivo;
    int premioActual;
    int pasoPremio;
    int saldoInicial;           

    void actualizarTextosPremio();
    void avanzarPremio();
    QPushButton *btnSiguiente;
    QPushButton *btnRepetir;
    QPushButton *btnMapa;
};

#endif 
