#ifndef WINSCREEN_H
#define WINSCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>
#include <QPushButton>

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
    QLabel *lblPremio;          // "+50 EuroDolares" ganados en este nivel
    QLabel *lblSaldo;           // saldo total de la cuenta
    QPushButton *btnSiguiente;
    QPushButton *btnRepetir;
    QPushButton *btnMapa;
};

#endif // WINSCREEN_H
