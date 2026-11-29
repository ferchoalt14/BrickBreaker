#include "pruebamotor.h"
#include "configjuego.h"
#include <QApplication>
#include <QColor>
#include <QPainter>
#include <QLabel>

pruebaMotor::pruebaMotor(QWidget *parent): QGraphicsView(parent), nivelActual(Config::NIVEL_1){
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

    if (tecla == Qt::Key_Left || tecla == Qt::Key_A) {
        paleta->setIzquierda(presionada);
    } else if (tecla == Qt::Key_Right || tecla == Qt::Key_D) {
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
    lblVidas->setText(QString("Vidas: %1").arg(vidas));
    lblVidas->adjustSize();
}

void pruebaMotor::actualizarPuntos(int puntos) {
    lblPuntos->setText(QString("Puntos: %1").arg(puntos));
    lblPuntos->adjustSize();
}
