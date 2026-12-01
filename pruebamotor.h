#ifndef PRUEBAMOTOR_H
#define PRUEBAMOTOR_H

#include <QGraphicsView>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QFocusEvent>
#include <QLabel>
#include <QPixmap>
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
    QLabel *lblInicio;         // cartel "Haz clic para iniciar el nivel"
    QLabel *lblDev;            // "DEV": aviso visible solo en modo desarrollador
    int esquemaControles;      // Config::ESQUEMA_FLECHAS o ESQUEMA_WASD
    bool modoDev;
    PauseScreen *panelPausa;   // menu de pausa (solo se abre con Escape)
    int nivelActual;
    QPixmap fondoNivel;        // fondo del nivel actual (ya escalado y oscurecido)
    int nivelDelFondo;         // de que nivel es ese fondo (para no recargarlo si no cambia)

    void cargarFondoNivel(int nivel);   // >>> REPISA: imagen y oscurecido salen de Config::fondoNivel
    void manejarTecla(int tecla, bool presionada);
    void comenzarNivel();      // quita el cartel y arranca el nivel (clic, Espacio o Enter)
    void alternarPausa();      // Escape: pausa si esta jugando, continua si ya esta en pausa
    void ocultarPausa();
    QLabel* crearEtiquetaHUD(const QString &texto, int x);   // >>> REPISA HUD: una linea por dato nuevo

signals:
    void salirPresionado();             // "Volver al mapa" desde el menu de pausa
    void reiniciarPresionado();         // "Reiniciar nivel" desde el menu de pausa
    void nivelGanado(int nivel, int puntos, int tiempoUsadoS, int estrellas, int bonoTiempo, int bonoVidas);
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
    void mousePressEvent(QMouseEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void focusOutEvent(QFocusEvent *event) override;
    void drawBackground(QPainter *painter, const QRectF &rect) override;   // dibuja el fondo del nivel

public:
    explicit pruebaMotor(QWidget *parent = nullptr);
    ~pruebaMotor() override;
    void iniciar(int nivel);

    // Cual par de teclas mueve la paleta (se elige en Configuracion)
    void setEsquemaControles(int esquema) { esquemaControles = esquema; }
    // Modo desarrollador (solo si Config::DEV_MODO_DISPONIBLE): vidas infinitas y tecla P = pasar el nivel
    void setModoDev(bool activo);
};

#endif // PRUEBAMOTOR_H
