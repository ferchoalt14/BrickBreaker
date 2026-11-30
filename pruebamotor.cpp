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

    // >>> REPISA DEL CARTEL DE INICIO: texto y posicion (centrado, entre los ladrillos y la paleta)
    const char* TEXTO_INICIO = "Haz clic para iniciar el nivel";
    const int CARTEL_ANCHO = 460;
    const int CARTEL_ALTO = 100;
    const int CARTEL_Y = 335;
}

pruebaMotor::pruebaMotor(QWidget *parent)
    : QGraphicsView(parent), esquemaControles(Config::ESQUEMA_FLECHAS), modoDev(false),
      nivelActual(Config::NIVEL_1), nivelDelFondo(-1){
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

    // Cartel de inicio: se ve mientras el nivel esta quieto esperando el clic
    lblInicio = new QLabel(viewport());
    lblInicio->setAlignment(Qt::AlignCenter);
    lblInicio->setStyleSheet(
        "QLabel { color: #ffffff; background-color: rgba(8, 10, 30, 215);"
        "  border: 2px solid #00e5ff; border-radius: 12px; font-size: 20px; font-weight: bold; }");
    lblInicio->setGeometry((820 - CARTEL_ANCHO) / 2, CARTEL_Y, CARTEL_ANCHO, CARTEL_ALTO);
    lblInicio->setAttribute(Qt::WA_TransparentForMouseEvents);   // el clic pasa a la vista
    lblInicio->hide();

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
    cargarFondoNivel(nivel);
    ocultarPausa();                      // por si se reinicia desde el menu de pausa
    lblNivel->setText(QString("Nivel %1 \u2022 %2").arg(nivel).arg(nombreDeNivel(nivel)));
    lblNivel->adjustSize();
    motor->iniciar(nivel);               // deja el nivel armado pero quieto

    lblInicio->setText(QString("<div align='center'><span style='font-size:22px; color:#ffd24a;'>"
                               "Nivel %1 \u2022 %2</span><br>%3</div>")
                           .arg(nivel).arg(nombreDeNivel(nivel)).arg(QString::fromUtf8(TEXTO_INICIO)));
    lblInicio->show();
    lblInicio->raise();
    setFocus();
}

// Quita el cartel y el nivel empieza a correr.
void pruebaMotor::comenzarNivel() {
    if (!motor->estaEsperando()) {
        return;
    }
    lblInicio->hide();
    motor->comenzar();
    setFocus();
}

void pruebaMotor::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton && motor->estaEsperando()) {
        comenzarNivel();
        return;
    }
    QGraphicsView::mousePressEvent(event);
}

// Carga la imagen de fondo del nivel (Config::fondoNivel), la estira al tamano de la vista
// (igual que las demas pantallas) y la oscurece un poco. Solo recarga si cambia el nivel.
void pruebaMotor::cargarFondoNivel(int nivel) {
    if (nivel == nivelDelFondo) {
        return;
    }
    nivelDelFondo = nivel;

    QPixmap original(QString::fromUtf8(Config::fondoNivel(nivel)));
    if (original.isNull()) {
        fondoNivel = QPixmap();              // sin imagen: drawBackground usa el color liso
        viewport()->update();
        return;
    }
    fondoNivel = original.scaled(size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    QPainter pintor(&fondoNivel);
    pintor.fillRect(fondoNivel.rect(), QColor(0, 0, 0, Config::FONDO_OSCURECER));
    pintor.end();
    viewport()->update();
}

// La escena (800 x 600) queda centrada en la vista (820 x 620): el fondo cubre toda la vista.
void pruebaMotor::drawBackground(QPainter *painter, const QRectF &rect) {
    if (fondoNivel.isNull()) {
        QGraphicsView::drawBackground(painter, rect);       // color liso de siempre
        return;
    }
    const double dx = (width() - Config::ESCENA_ANCHO) / 2.0;
    const double dy = (height() - Config::ESCENA_ALTO) / 2.0;
    // "rect" es solo la parte que hay que repintar: se copia ese pedazo de la imagen
    painter->drawPixmap(rect.toRect(), fondoNivel, rect.translated(dx, dy).toRect());
}

void pruebaMotor::setModoDev(bool activo) {
    modoDev = Config::DEV_MODO_DISPONIBLE && activo;
    motor->setModoDev(modoDev);
    lblDev->setVisible(modoDev);
}

// ---------------- Pausa (solo con Escape) ----------------

void pruebaMotor::alternarPausa() {
    if (motor->estaEsperando()) {
        return;                          // antes de empezar no hay nada que pausar
    }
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
    lblInicio->hide();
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
    if (motor->estaEsperando() && (event->key() == Qt::Key_Space || event->key() == Qt::Key_Return ||
                                   event->key() == Qt::Key_Enter)) {
        comenzarNivel();                     // tambien se puede empezar con Espacio o Enter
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
