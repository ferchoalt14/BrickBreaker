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

// La ventana del juego: muestra la escena, el HUD (tiempo, vidas, puntos)
// y traduce teclado/mouse a ordenes para la paleta.
class pruebaMotor : public QGraphicsView
{
    Q_OBJECT
private:
    MotorJuego *motor;

    QLabel *flashVida;
    QLabel *lblLluvia;
    QVariantAnimation *animacionFlash;
    unsigned int generacionPartida = 0; // invalida avisos de derrota pendientes
    void mostrarFlashVida();
    void limpiarFlashVida();

    QLabel *lblTimer;
    QLabel *lblVidas;
    QLabel *lblPuntos;
    QLabel *lblNivel;
    QLabel *lblInicio;         // cartel "Haz clic para iniciar el nivel"
    QLabel *lblRacha;          // "Racha: N" (solo en modo libre)
    bool modoLibre;
    int racha;
    QLabel *lblDev;            // "DEV": aviso visible solo en modo desarrollador
    QLabel *lblBolaDev;        // nombre de la bola en uso (solo en modo desarrollador, tecla B la cambia)
    int esquemaControles;      // Config::ESQUEMA_FLECHAS o ESQUEMA_WASD
    bool modoDev;
    PauseScreen *panelPausa;   // menu de pausa (solo se abre con Escape)
    int nivelActual;
    QPixmap fondoNivel;        // fondo del nivel actual (ya escalado y oscurecido)
    int nivelDelFondo;         // de que nivel es ese fondo (para no recargarlo si no cambia)

    void cargarFondoNivel(int nivel, bool libre);   // >>> REPISA: imagen y oscurecido salen de Config::fondoNivel (o FONDO_MODO_LIBRE)
    void manejarTecla(int tecla, bool presionada);
    void mostrarBolaDev();     // actualiza el rotulo con el nombre de la bola en uso
    void comenzarNivel();      // quita el cartel y arranca el nivel (clic, Espacio o Enter)
    void alternarPausa();      // Escape: pausa si esta jugando, continua si ya esta en pausa
    void ocultarPausa();
    QLabel* crearEtiquetaHUD(const QString &texto, int x);   // >>> REPISA HUD: una linea por dato nuevo

signals:
    void pausaCambiada(bool pausado);
    void salirPresionado();             // "Volver al mapa" desde el menu de pausa
    void reiniciarPresionado();         // "Reiniciar nivel" desde el menu de pausa
    void nivelGanado(int nivel, int puntos, int tiempoUsadoS, int estrellas, int bonoTiempo, int bonoVidas);
    void nivelPerdido(int nivel, RazonDerrota razon, int bloquesFaltantes, int puntos);
    void escenarioLibreCompletado(int nivel);   // modo libre: escenario limpiado
    void bolaDevCambiada(int indice);           // modo dev: se cambio la bola con la tecla B (la tienda la recuerda)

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
    void iniciar(int nivel, bool libre = false, int rachaActual = 0);
    void enlazarAjustes(AjustesSonido *ajustes) { panelPausa->enlazarAjustes(ajustes); }
    void nuevaSesionLibre() { motor->nuevaSesionLibre(); }

    // Cual par de teclas mueve la paleta (se elige en Configuracion)
    void setEsquemaControles(int esquema) { esquemaControles = esquema; }
    // Modo desarrollador (solo si Config::DEV_MODO_DISPONIBLE): vidas infinitas y tecla P = pasar el nivel
    void setModoDev(bool activo);
    // Apariencia de la bola (indice de SkinBola); main.cpp la pone al empezar cada nivel.
    void setSkinBola(int indice);
};

#endif // PRUEBAMOTOR_H
