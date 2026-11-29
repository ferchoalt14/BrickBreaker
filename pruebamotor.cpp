#include "pruebamotor.h"
#include "configjuego.h"
#include <QApplication>
#include <QColor>
#include <QPainter>
#include <QLabel>

namespace {
    // >>> REPISA DE TECLAS DEV: tecla que pasa el nivel al instante en modo desarrollador
    // (para otra tecla: Qt::Key_F9, Qt::Key_N, etc.)
    const int TECLA_DEV_GANAR = Qt::Key_P;
}

pruebaMotor::pruebaMotor(QWidget *parent)
    : QGraphicsView(parent), esquemaControles(Config::ESQUEMA_FLECHAS), modoDev(false),
      nivelActual(Config::NIVEL_1){
    motor = new MotorJuego(this);
    setScene(motor->get_escena());
    setFixedSize(820, 620);
    setWindowTitle("Prueba de MotorJuego - Brick Breaker");

    setBackgroundBrush(QColor("#0b0f1e"));
    setRenderHint(QPainter::Antialiasing);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setFocusPolicy(Qt::StrongFocus);
    viewport()->setMouseTracking(true);

    // HUD (barra superior)
    lblTimer = crearEtiquetaHUD("00:00", 20);
    lblVidas = crearEtiquetaHUD("Vidas: 0", 130);
    lblPuntos = crearEtiquetaHUD("Puntos: 0", 260);
    lblNivel = crearEtiquetaHUD("Nivel", 440);
    lblDev = crearEtiquetaHUD(QString::fromUtf8("DEV \xC2\xB7 P"), 722);   // "DEV · P": recuerda la tecla para pasar nivel
    lblDev->setStyleSheet(
        "QLabel { color: #ff5c7a; background-color: rgba(8, 10, 30, 200);"
        "  border: 1px solid #ff5c7a; border-radius: 6px;"
        "  padding: 4px 10px; font-size: 16px; font-weight: bold; }");
    lblDev->hide();

    // Menu de pausa: tapa toda la vista y empieza oculto. Se abre con Escape.
    panelPausa = new PauseScreen(this);
    panelPausa->move(0, 0);
    panelPausa->hide();
    connect(panelPausa, &PauseScreen::continuarClicked, this, &pruebaMotor::alContinuar);
    connect(panelPausa, &PauseScreen::reiniciarClicked, this, &pruebaMotor::alReiniciar);
    connect(panelPausa, &PauseScreen::mapaClicked, this, &pruebaMotor::alSalir);
    connect(motor, &MotorJuego::segundoTranscurrido, this, &pruebaMotor::actualizarTimer);
    connect(motor, &MotorJuego::vidasCambiaron, this, &pruebaMotor::actualizarVidas);
    connect(motor, &MotorJuego::puntosCambiaron, this, &pruebaMotor::actualizarPuntos);

    // El motor avisa el resultado y la vista lo reenvia hacia main.cpp
    connect(motor, &MotorJuego::nivelGanado, this, &pruebaMotor::nivelGanado);
    connect(motor, &MotorJuego::nivelPerdido, this, &pruebaMotor::nivelPerdido);
}

pruebaMotor::~pruebaMotor() {
    delete motor;
    motor = nullptr;
}

void pruebaMotor::iniciar(int nivel) {
    nivelActual = nivel;
    ocultarPausa();                      // por si se reinicia desde el menu de pausa
    lblNivel->setText(QString("Nivel %1 \u2022 %2").arg(nivel).arg(nombreDeNivel(nivel)));
    lblNivel->adjustSize();
    motor->iniciar(nivel);
}

void pruebaMotor::setModoDev(bool activo) {
    modoDev = Config::DEV_MODO_DISPONIBLE && activo;
    motor->setModoDev(modoDev);
    lblDev->setVisible(modoDev);
}

// ---------------- Pausa (solo con Escape) ----------------

void pruebaMotor::alternarPausa() {
    if (motor->estaPausado()) {
        alContinuar();
    } else if (motor->estaEnJuego()) {   // no se puede pausar si el nivel ya termino
        motor->pausar();
        panelPausa->setNivel(nivelActual);
        panelPausa->show();
        panelPausa->raise();
        setFocus();                      // el teclado se queda en la vista para que Escape siga funcionando
    }
}

void pruebaMotor::ocultarPausa() {
    panelPausa->hide();
}

void pruebaMotor::alContinuar() {
    ocultarPausa();
    motor->reanudar();
    setFocus();
}

// Reinicia el nivel desde cero (main.cpp vuelve a llamar a iniciar()).
void pruebaMotor::alReiniciar() {
    ocultarPausa();
    emit reiniciarPresionado();
}

// Al salir a mitad de partida se detiene el motor (si no, seguiria corriendo de fondo).
void pruebaMotor::alSalir() {
    ocultarPausa();
    motor->detener();
    motor->getPaleta()->detener();
    emit salirPresionado();
}

// Teclas de movimiento: se guarda si estan presionadas o no.
// La paleta se mueve cada cuadro mientras la tecla siga abajo.
// >>> REPISA DE TECLAS: aqui se agregan mas teclas (disparo laser, etc.)
// La pausa (Escape) se maneja en keyPressEvent.
void pruebaMotor::manejarTecla(int tecla, bool presionada) {
    Paleta *paleta = motor->getPaleta();

    // Solo cuenta el par de teclas elegido en Configuracion
    const int teclaIzquierda = (esquemaControles == Config::ESQUEMA_WASD) ? Qt::Key_A : Qt::Key_Left;
    const int teclaDerecha   = (esquemaControles == Config::ESQUEMA_WASD) ? Qt::Key_D : Qt::Key_Right;

    if (tecla == teclaIzquierda) {
        paleta->setIzquierda(presionada);
    } else if (tecla == teclaDerecha) {
        paleta->setDerecha(presionada);
    }
}

void pruebaMotor::keyPressEvent(QKeyEvent *event) {
    if (event->isAutoRepeat()) {
        return;
    }
    if (event->key() == Qt::Key_Escape) {    // unica forma de abrir (o cerrar) la pausa
        alternarPausa();
        return;
    }
    if (Config::DEV_MODO_DISPONIBLE && modoDev && event->key() == TECLA_DEV_GANAR) {
        motor->forzarVictoria();             // modo desarrollador: pasar el nivel al instante
        return;
    }
    manejarTecla(event->key(), true);
    QGraphicsView::keyPressEvent(event);
}

void pruebaMotor::keyReleaseEvent(QKeyEvent *event) {
    if (event->isAutoRepeat()) {
        return;
    }
    manejarTecla(event->key(), false);
    QGraphicsView::keyReleaseEvent(event);
}

// Si la ventana pierde el foco con una tecla presionada, la paleta se detiene
void pruebaMotor::focusOutEvent(QFocusEvent *event) {
    motor->getPaleta()->detener();
    QGraphicsView::focusOutEvent(event);
}

// Interruptor en configjuego.h: PALETA_SIGUE_MOUSE
void pruebaMotor::mouseMoveEvent(QMouseEvent *event) {
    if (Config::PALETA_SIGUE_MOUSE) {
        motor->getPaleta()->centrarEn(mapToScene(event->position().toPoint()).x());
    }
    QGraphicsView::mouseMoveEvent(event);
}

// ---------------- HUD ----------------

QLabel* pruebaMotor::crearEtiquetaHUD(const QString &texto, int x) {
    QLabel *label = new QLabel(texto, viewport());
    label->setStyleSheet(
        "QLabel { color: #00e5ff; background-color: rgba(8, 10, 30, 200);"
        "  border: 1px solid #00e5ff; border-radius: 6px;"
        "  padding: 4px 10px; font-size: 16px; font-weight: bold; }");
    label->move(x, 8);
    label->adjustSize();
    label->show();
    return label;
}

void pruebaMotor::actualizarTimer(int tiempoRestante) {
    lblTimer->setText(formatearTiempo(tiempoRestante));
    lblTimer->adjustSize();
}

void pruebaMotor::actualizarVidas(int vidas) {
    // Modo desarrollador con vidas infinitas: se muestra el simbolo de infinito
    if (Config::DEV_MODO_DISPONIBLE && modoDev && Config::DEV_VIDAS_INFINITAS) {
        lblVidas->setText(QString::fromUtf8("Vidas: \xE2\x88\x9E"));
    } else {
        lblVidas->setText(QString("Vidas: %1").arg(vidas));
    }
    lblVidas->adjustSize();
}

void pruebaMotor::actualizarPuntos(int puntos) {
    lblPuntos->setText(QString("Puntos: %1").arg(puntos));
    lblPuntos->adjustSize();
}
