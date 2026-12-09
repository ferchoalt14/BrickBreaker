#ifndef ENDINGSCREEN_H
#define ENDINGSCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>
#include <QPushButton>
#include <QTimer>



class EndingScreen : public QWidget
{
    Q_OBJECT

public:
    explicit EndingScreen(QWidget *parent = nullptr);

    void mostrarResultado(int nivel, int puntos, int tiempoUsadoS,
                          int premioEuroDolares, int saldoEuroDolares);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void construirInterfaz();
    void actualizarTextosPremio();
    void avanzarPremio();

    QPixmap fondo;              
    QLabel *lblTitulo;
    QLabel *lblMensaje;
    QLabel *lblDatos;
    QLabel *lblIconoEuro;
    QLabel *lblPremio;
    QLabel *lblSaldo;

    
    QTimer *timerPremio;
    int premioObjetivo;
    int premioActual;
    int pasoPremio;
    int saldoInicial;
};

class IsaFinalScreen : public QWidget
{
    Q_OBJECT
public:
    explicit IsaFinalScreen(QWidget *parent = nullptr);
signals:
    void verCreditos();
    void continuarJugando();
protected:
    void paintEvent(QPaintEvent *event) override;
};

#endif 
