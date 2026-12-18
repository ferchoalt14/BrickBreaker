#ifndef WINSCREEN_H
#define WINSCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include "estrellaswidget.h"

// Pantalla de victoria (fondo winScreen): nivel, puntaje, tiempo, estrellas y premio.
class WinScreen : public QWidget
{
    Q_OBJECT

public:
    explicit WinScreen(QWidget *parent = nullptr);

    // >>> REPISA: para mostrar un dato nuevo, agregar un parametro aqui y una linea en winscreen.cpp
    // puntos = puntaje final; estrellas de 1 a 3; bonoTiempo y bonoVidas se muestran como desglose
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
    EstrellasWidget *estrellasWidget;   // las 3 estrellas del centro
    QLabel *lblDesglose;                // "Ladrillos + Tiempo + Vidas"
    QLabel *lblIconoEuro;       // logo de EuroDolares (PNG con fondo transparente)
    QLabel *lblPremio;          // "+ 50" ganados en este nivel (sube contando)
    QLabel *lblSaldo;           // saldo total de la cuenta (tambien sube contando)

    // Animacion de suma: los numeros suben de a poco hasta el premio
    QTimer *timerPremio;
    int premioObjetivo;
    int premioActual;
    int pasoPremio;
    int saldoInicial;           // saldo antes de ganar este nivel

    void actualizarTextosPremio();
    void avanzarPremio();
    QPushButton *btnSiguiente;
    QPushButton *btnRepetir;
    QPushButton *btnMapa;
};

#endif // WINSCREEN_H
