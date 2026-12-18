#ifndef ENDINGSCREEN_H
#define ENDINGSCREEN_H

#include <QWidget>
#include <QPixmap>
#include <QLabel>
#include <QPushButton>
#include <QTimer>

// Pantalla FINAL del juego (fondo endingScreen): se muestra al ganar el ultimo nivel.
// Cuenta la victoria sobre las megacorporaciones y muestra el premio en EuroDolares.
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

    QPixmap fondo;              // la imagen ya escalada al ancho de la ventana
    QLabel *lblTitulo;
    QLabel *lblMensaje;
    QLabel *lblDatos;
    QLabel *lblIconoEuro;
    QLabel *lblPremio;
    QLabel *lblSaldo;

    // Animacion de suma: los numeros suben de a poco hasta el premio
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

#endif // ENDINGSCREEN_H
