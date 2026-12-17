#include "efectossonido.h"
#include "skinboton.h"
#include "pruebamotor.h"
#include "configjuego.h"
#include <QApplication>
#include <QColor>
#include <QPainter>
#include <QLabel>
#include <QTimer>

namespace {
    
    
    const int TECLA_DEV_GANAR = Qt::Key_P;

    
    const int TECLA_DEV_BOLA = Qt::Key_B;

    
    const char* TEXTO_INICIO = "Haz clic o presiona A/D o las flechas<br>para iniciar el nivel<br><span style='font-size:15px; color:#00e5ff;'>Presiona ESC para pausar el juego</span>";
    const int CARTEL_ANCHO = 460;
    const int CARTEL_ALTO = 148;
    const int CARTEL_Y = 335;
}

pruebaMotor::pruebaMotor(QWidget *parent)
    : QGraphicsView(parent), modoLibre(false), racha(0), esquemaControles(Config::ESQUEMA_FLECHAS), modoDev(false),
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

    
    lblTimer = crearEtiquetaHUD("00:00", 20);
    lblVidas = crearEtiquetaHUD("Vidas: 0", 130);
    lblPuntos = crearEtiquetaHUD("Puntos: 0", 260);
    lblNivel = crearEtiquetaHUD("Nivel", 440);
    lblRacha = crearEtiquetaHUD("Racha: 0", 640);
    lblRacha->setStyleSheet(
        "QLabel { color: #ffd24a; background-color: rgba(8, 10, 30, 200);"
        "  border: 1px solid #ffd24a; border-radius: 6px;"
        "  padding: 4px 10px; font-size: 16px; font-weight: bold; }");
    lblRacha->hide();
    lblDev = crearEtiquetaHUD(QString::fromUtf8("DEV \xC2\xB7 P"), 722);   
    lblDev->setStyleSheet(
        "QLabel { color: #ff5c7a; background-color: rgba(8, 10, 30, 200);"
        "  border: 1px solid #ff5c7a; border-radius: 6px;"
        "  padding: 4px 10px; font-size: 16px; font-weight: bold; }");
    lblDev->move(722, 38);
    lblDev->hide();

    
    lblBolaDev = crearEtiquetaHUD("Bola", 310);
    lblBolaDev->move(310, 36);
    lblBolaDev->setStyleSheet(
        "QLabel { color: #ff5c7a; background-color: rgba(8, 10, 30, 200);"
        "  border: 1px solid #ff5c7a; border-radius: 6px;"
        "  padding: 1px 8px; font-size: 13px; font-weight: bold; }");
    lblBolaDev->hide();

    
    lblInicio = new QLabel(viewport());
    lblInicio->setAlignment(Qt::AlignCenter);
    lblInicio->setStyleSheet(
        "QLabel { color: #ffffff; background-color: rgba(8, 10, 30, 215);"
        "  border: 2px solid #00e5ff; border-radius: 12px; font-size: 20px; font-weight: bold; }");
    lblInicio->setGeometry((820 - CARTEL_ANCHO) / 2, CARTEL_Y, CARTEL_ANCHO, CARTEL_ALTO);
    lblInicio->setAttribute(Qt::WA_TransparentForMouseEvents);   
    lblInicio->hide();

    auto *btnPausa = new QPushButton(QStringLiteral("Ⅱ"), viewport());
    btnPausa->setGeometry(780, 8, 32, 28);
    btnPausa->setToolTip("Pausa (Esc)");
    btnPausa->setFocusPolicy(Qt::NoFocus);
    btnPausa->setCursor(Qt::PointingHandCursor);
    btnPausa->setStyleSheet("QPushButton { color: #00e5ff; background: #151630; border: 1px solid #00e5ff; border-radius: 5px; font-weight: bold; font-size: 17px; }"
                            "QPushButton:hover { background: #7a3cff; color: white; }");
    connect(btnPausa, &QPushButton::clicked, this, &pruebaMotor::alternarPausa);

    
    panelPausa = new PauseScreen(this);
    panelPausa->move(0, 0);
    panelPausa->hide();
    connect(panelPausa, &PauseScreen::continuarClicked, this, &pruebaMotor::alContinuar);
    connect(panelPausa, &PauseScreen::reiniciarClicked, this, &pruebaMotor::alReiniciar);
    connect(panelPausa, &PauseScreen::mapaClicked, this, &pruebaMotor::alSalir);
    connect(motor, &MotorJuego::segundoTranscurrido, this, &pruebaMotor::actualizarTimer);
    connect(motor, &MotorJuego::vidasCambiaron, this, &pruebaMotor::actualizarVidas);
    connect(motor, &MotorJuego::puntosCambiaron, this, &pruebaMotor::actualizarPuntos);

    
    lblLluvia = new QLabel(viewport());
    lblLluvia->setAlignment(Qt::AlignCenter);
    lblLluvia->setAttribute(Qt::WA_TransparentForMouseEvents);
    lblLluvia->hide();
    connect(motor, &MotorJuego::lluviaPowerUps, this, [this](int segundos, bool anuncio) {
        if (segundos <= 0) { lblLluvia->hide(); return; }
        if (anuncio) {
            lblLluvia->setGeometry(viewport()->rect());
            lblLluvia->setStyleSheet("QLabel { color: #fff3a0; background-color: rgba(9, 15, 42, 85);"
                                    " font-size: 48px; font-weight: 900; border: none; }");
            lblLluvia->setText("LLUVIA DE POWER UPS");
        } else {
            lblLluvia->setGeometry((viewport()->width() - 340) / 2, 565, 340, 32);
            lblLluvia->setStyleSheet("QLabel { color: #fff3a0; background-color: rgba(9, 15, 42, 180);"
                                    " font-size: 18px; font-weight: bold; border: 1px solid #ffd24a; border-radius: 6px; }");
            lblLluvia->setText(QString("LLUVIA DE POWER UPS  |  %1 s").arg(segundos));
        }
        lblLluvia->show();
        lblLluvia->raise();
    });

    
    flashVida = new QLabel(viewport());
    flashVida->setAttribute(Qt::WA_TransparentForMouseEvents);
    flashVida->hide();
    animacionFlash = new QVariantAnimation(this);
    animacionFlash->setDuration(300);
    animacionFlash->setStartValue(85);
    animacionFlash->setEndValue(0);
    connect(animacionFlash, &QVariantAnimation::valueChanged, this, [this](const QVariant &valor) {
        flashVida->setStyleSheet(QString("background-color: rgba(255, 0, 0, %1); border: none;")
                                 .arg(valor.toInt()));
    });
    connect(animacionFlash, &QVariantAnimation::finished, flashVida, &QLabel::hide);
    connect(motor, &MotorJuego::pelotaPerdida, this, &pruebaMotor::mostrarFlashVida);

    
    connect(motor, &MotorJuego::nivelGanado, this, &pruebaMotor::nivelGanado);
    connect(motor, &MotorJuego::nivelPerdido, this,
            [this](int nivel, RazonDerrota razon, int bloquesFaltantes, int puntos) {
        if (razon != RazonDerrota::SinVidas) {
            limpiarFlashVida();
            emit nivelPerdido(nivel, razon, bloquesFaltantes, puntos);
            return;
        }
        
        const unsigned int partida = generacionPartida;
        QTimer::singleShot(animacionFlash->duration(), this,
                           [this, partida, nivel, razon, bloquesFaltantes, puntos]() {
            if (partida != generacionPartida) return;
            limpiarFlashVida();
            emit nivelPerdido(nivel, razon, bloquesFaltantes, puntos);
        });
    });
    connect(motor, &MotorJuego::escenarioLibreCompletado, this, &pruebaMotor::escenarioLibreCompletado);
}

pruebaMotor::~pruebaMotor() {
    delete motor;
    motor = nullptr;
}

void pruebaMotor::mostrarFlashVida() {
    animacionFlash->stop();
    flashVida->setGeometry(viewport()->rect());
    flashVida->setStyleSheet("background-color: rgba(255, 0, 0, 85); border: none;");
    flashVida->raise();
    flashVida->show();
    animacionFlash->start();
}

void pruebaMotor::limpiarFlashVida() {
    animacionFlash->stop();
    flashVida->hide();
}

void pruebaMotor::iniciar(int nivel, bool libre, int rachaActual) {
    ++generacionPartida;
    limpiarFlashVida();
    nivelActual = nivel;
    modoLibre = libre;
    racha = rachaActual;
    lblRacha->setVisible(libre);
    lblRacha->setText(QString("Racha: %1").arg(racha));
    lblRacha->adjustSize();
    cargarFondoNivel(nivel, libre);
    ocultarPausa();                      
    lblNivel->setVisible(!libre);
    lblNivel->setText(QString("Nivel %1 \u2022 %2").arg(nivel).arg(nombreDeNivel(nivel)));
    lblNivel->adjustSize();
    motor->iniciar(nivel, libre, racha);        

    QString titulo = QString();
    if (libre) {
        titulo = QString("Modo libre \u2022 Racha %1\n").arg(racha);
    }
    if (!titulo.trimmed().isEmpty()) { titulo = titulo.trimmed() + "<br>"; }
    lblInicio->setText(QString("<div align='center'><span style='font-size:22px; color:#ffd24a;'>"
                               "%4Nivel %1 \u2022 %2</span><br>%3</div>")
                           .arg(nivel).arg(nombreDeNivel(nivel)).arg(QString::fromUtf8(TEXTO_INICIO))
                           .arg(titulo));
    if (libre) {
        lblInicio->setText(QString("<div align='center'><span style='font-size:22px; color:#ffd24a;'>Modo libre<br>Racha %1</span><br>%2</div>")
                           .arg(racha).arg(QString::fromUtf8(TEXTO_INICIO)));
    }
    lblInicio->show();
    lblInicio->raise();
    setFocus();
}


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



void pruebaMotor::cargarFondoNivel(int nivel, bool libre) {
    
    
    const int LLAVE_FONDO_LIBRE = 0;
    int llave = nivel;
    if (libre) {
        llave = LLAVE_FONDO_LIBRE;
    }
    if (llave == nivelDelFondo) {
        return;
    }
    nivelDelFondo = llave;

    const char * ruta = Config::fondoNivel(nivel);
    if (libre) {
        ruta = Config::FONDO_MODO_LIBRE;
    }
    QPixmap original(QString::fromUtf8(ruta));
    if (original.isNull()) {
        fondoNivel = QPixmap();              
        viewport()->update();
        return;
    }
    fondoNivel = original.scaled(size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    QPainter pintor(&fondoNivel);
    pintor.fillRect(fondoNivel.rect(), QColor(0, 0, 0, Config::FONDO_OSCURECER));
    pintor.end();
    viewport()->update();
}


void pruebaMotor::drawBackground(QPainter *painter, const QRectF &rect) {
    if (fondoNivel.isNull()) {
        QGraphicsView::drawBackground(painter, rect);       
        return;
    }
    const double dx = (width() - Config::ESCENA_ANCHO) / 2.0;
    const double dy = (height() - Config::ESCENA_ALTO) / 2.0;
    
    painter->drawPixmap(rect.toRect(), fondoNivel, rect.translated(dx, dy).toRect());
}

void pruebaMotor::setModoDev(bool activo) {
    modoDev = Config::DEV_MODO_DISPONIBLE && activo;
    motor->setModoDev(modoDev);
    lblDev->setVisible(modoDev);
    lblBolaDev->setVisible(modoDev);
    mostrarBolaDev();
}


void pruebaMotor::setSkinBola(int indice) {
    motor->setSkinBola(indice);
    mostrarBolaDev();
}

void pruebaMotor::mostrarBolaDev() {
    const QString nombre = QString::fromUtf8(SkinBola::nombre(motor->getSkinBola())).mid(5);   
    lblBolaDev->setText(QString("Bola: %1 [B]").arg(nombre));
    lblBolaDev->adjustSize();
}



void pruebaMotor::alternarPausa() {
    if (motor->estaEsperando()) {
        return;                          
    }
    if (motor->estaPausado()) {
        if (panelPausa->configuracionAbierta()) { panelPausa->mostrarConfiguracion(false); return; }
        alContinuar();
    } else if (motor->estaEnJuego()) {   
        motor->pausar();
        emit pausaCambiada(true);
        EfectosSonido::pausa();
        panelPausa->setNivel(nivelActual);
        panelPausa->show();
        panelPausa->raise();
        setFocus();                      
    }
}

void pruebaMotor::ocultarPausa() {
    panelPausa->mostrarConfiguracion(false);
    panelPausa->hide();
}

void pruebaMotor::alContinuar() {
    ocultarPausa();
    motor->reanudar();
    emit pausaCambiada(false);
    setFocus();
}


void pruebaMotor::alReiniciar() {
    ocultarPausa();
    emit reiniciarPresionado();
}


void pruebaMotor::alSalir() {
    ++generacionPartida;
    limpiarFlashVida();
    ocultarPausa();
    lblInicio->hide();
    motor->detener();
    motor->getPaleta()->detener();
    emit salirPresionado();
}





void pruebaMotor::manejarTecla(int tecla, bool presionada) {
    Paleta *paleta = motor->getPaleta();

<<<<<<< HEAD
    // Solo cuenta el par de teclas elegido en Configuracion
    int teclaIzquierda = Qt::Key_Left;
    if ((esquemaControles == Config::ESQUEMA_WASD)) {
        teclaIzquierda = Qt::Key_A;
    }
    int teclaDerecha   = Qt::Key_Right;
    if ((esquemaControles == Config::ESQUEMA_WASD)) {
        teclaDerecha = Qt::Key_D;
    }
=======
    
    const int teclaIzquierda = (esquemaControles == Config::ESQUEMA_WASD) ? Qt::Key_A : Qt::Key_Left;
    const int teclaDerecha   = (esquemaControles == Config::ESQUEMA_WASD) ? Qt::Key_D : Qt::Key_Right;
>>>>>>> 912a6878d64528b7607a95856f31921355f06ae6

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
    if (event->key() == Qt::Key_Escape) {    
        alternarPausa();
        return;
    }
    const int tecla = event->key();
    const bool teclaMovimiento = tecla == Qt::Key_A || tecla == Qt::Key_D ||
                                 tecla == Qt::Key_Left || tecla == Qt::Key_Right;
    if (motor->estaEsperando() && (teclaMovimiento || tecla == Qt::Key_Space ||
                                   tecla == Qt::Key_Return || tecla == Qt::Key_Enter)) {
        comenzarNivel();
        
        if (teclaMovimiento) manejarTecla(tecla, true);
        event->accept();
        return;
    }
    if (Config::DEV_MODO_DISPONIBLE && modoDev && event->key() == TECLA_DEV_GANAR) {
        motor->forzarVictoria();             
        return;
    }
    if (Config::DEV_MODO_DISPONIBLE && modoDev && event->key() == TECLA_DEV_BOLA) {
        const int siguiente = (motor->getSkinBola() + 1) % SkinBola::TOTAL;   
        setSkinBola(siguiente);
        emit bolaDevCambiada(siguiente);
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


void pruebaMotor::focusOutEvent(QFocusEvent *event) {
    motor->getPaleta()->detener();
    QGraphicsView::focusOutEvent(event);
}


void pruebaMotor::mouseMoveEvent(QMouseEvent *event) {
    if (Config::PALETA_SIGUE_MOUSE) {
        motor->getPaleta()->centrarEn(mapToScene(event->position().toPoint()).x());
    }
    QGraphicsView::mouseMoveEvent(event);
}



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
    
    if (modoLibre || (Config::DEV_MODO_DISPONIBLE && modoDev && Config::DEV_VIDAS_INFINITAS)) {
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
