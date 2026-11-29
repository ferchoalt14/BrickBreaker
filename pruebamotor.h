#ifndef PRUEBAMOTOR_H
#define PRUEBAMOTOR_H

#include <QGraphicsView>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QFocusEvent>
#include <QLabel>
#include "motorjuego.h"
#include "resultado.h"
#include "pausescreen.h"

// La ventana del juego: muestra la escena, el HUD (tiempo, vidas, puntos)
// y traduce teclado/mouse a ordenes para la paleta.
class pruebaMotor : public QGraphicsView
{
    Q_OBJECT
private:
    MotorJuego *motor;

    QLabel *lblTimer;
    QLabel *lblVidas;
    QLabel *lblPuntos;
    QLabel *lblNivel;
    PauseScreen *panelPausa;   // menu de pausa (solo se abre con Escape)
    int nivelActual;

    void manejarTecla(int tecla, bool presionada);
    void alternarPausa();      // Escape: pausa si esta jugando, continua si ya esta en pausa
    void ocultarPausa();
    QLabel* crearEtiquetaHUD(const QString &texto, int x);   // >>> REPISA HUD: una linea por dato nuevo

signals:
    void salirPresionado();             // "Volver al mapa" desde el menu de pausa
    void reiniciarPresionado();         // "Reiniciar nivel" desde el menu de pausa
    void nivelGanado(int nivel, int puntos, int tiempoUsadoS);
    void nivelPerdido(int nivel, RazonDerrota razon, int bloquesFaltantes, int puntos);

private slots:
    void actualizarTimer(int tiempoRestante);
    void actualizarVidas(int vidas);
    void actualizarPuntos(int puntos);
    void alSalir();
    void alContinuar();
    void alReiniciar();

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void focusOutEvent(QFocusEvent *event) override;

public:
    explicit pruebaMotor(QWidget *parent = nullptr);
    ~pruebaMotor() override;
    void iniciar(int nivel);
};

#endif // PRUEBAMOTOR_H
