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

signals:
    void repetirClicked();
    void mapaClicked();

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
    QPushButton *btnRepetir;
    QPushButton *btnMapa;

    // Animacion de suma: los numeros suben de a poco hasta el premio
    QTimer *timerPremio;
    int premioObjetivo;
    int premioActual;
    int pasoPremio;
    int saldoInicial;
};

#endif // ENDINGSCREEN_H
