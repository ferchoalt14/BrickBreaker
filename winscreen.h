#ifndef WINSCREEN_H
#define WINSCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>
#include <QPushButton>
#include <QTimer>

// Pantalla de victoria (fondo winScreen): nivel, puntaje y tiempo.
class WinScreen : public QWidget
{
    Q_OBJECT

public:
    explicit WinScreen(QWidget *parent = nullptr);

    // >>> REPISA: para mostrar un dato nuevo, agregar un parametro aqui y una linea en winscreen.cpp
    void mostrarResultado(int nivel, int puntos, int tiempoUsadoS, bool haySiguiente,
                          int premioEuroDolares, int saldoEuroDolares);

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
