#include "skinboton.h"
#include "winscreen.h"
#include "resultado.h"
#include "configjuego.h"
#include <QFrame>
#include <QPainter>

WinScreen::WinScreen(QWidget *parent) : QWidget(parent)
{
    fondo = QPixmap(":/images/winScreen.jpg");
    setFixedSize(820, 620);
    construirInterfaz();
}

void WinScreen::construirInterfaz()
{
    setStyleSheet(
        "QLabel { background: transparent; color: #e8f6ff; font-size: 20px; }"
        "QLabel#titulo { color: #00e5ff; font-size: 36px; font-weight: bold; }"
        "QFrame#cajaPremio { background-color: rgba(0, 0, 0, 190);"
        "  border: 2px solid #ffd24a; border-radius: 14px; }"
        "QFrame#cajaPuntos { background-color: rgba(0, 0, 0, 190);"
        "  border: 2px solid #ffd24a; border-radius: 14px; }"
        "QLabel#premio { color: #ffd24a; font-size: 34px; font-weight: bold; }"
        "QLabel#saldo { color: #b9c2e6; font-size: 16px; }"
        "QLabel#desglose { color: #b9c2e6; font-size: 16px; font-weight: bold}"
        "QPushButton { background-color: #7a3cff; color: white; border: none;"
        "  border-radius: 8px; font-size: 15px; font-weight: bold; }"
        "QPushButton:hover { background-color: #9a63ff; }"
        "QPushButton:disabled { background-color: #2a2f4a; color: #7b84a8; }"
        "QPushButton#secundario { background-color: #1b2150; border: 2px solid #00e5ff; }"
        "QPushButton#secundario:hover { background-color: #2a3280; }"
        );

    lblTitulo = new QLabel(this);
    lblTitulo->setObjectName("titulo");
    lblTitulo->setAlignment(Qt::AlignCenter);
    lblTitulo->setGeometry(0, 14, 820, 56);

    lblDatos = new QLabel(this);
    lblDatos->setAlignment(Qt::AlignCenter);
    lblDatos->setGeometry(0, 70, 820, 32);

    // Estrellas: en el centro de la pantalla (>>> REPISA: x, y, ancho y alto del bloque de estrellas)
    estrellasWidget = new EstrellasWidget(this);
    estrellasWidget->setGeometry(210, 190, 400, 130);

    QFrame *cajaPuntos = new QFrame(this);
    cajaPuntos->setObjectName("cajaPuntos");
    cajaPuntos->setGeometry((this->width()-500)/2, 326, 500, 40);

    // Desglose del puntaje, justo debajo de las estrellas
    lblDesglose = new QLabel(cajaPuntos);
    lblDesglose->setObjectName("desglose");
    lblDesglose->setAlignment(Qt::AlignCenter);
    lblDesglose->setGeometry(0, 0, 500, 40);

    // Caja del premio (bajada para dejar el centro a las estrellas):
    // logo de EuroDolares (sin fondo) + "+ N" que sube contando + saldo total
    QFrame *cajaPremio = new QFrame(this);
    cajaPremio->setObjectName("cajaPremio");
    cajaPremio->setGeometry(190, 410, 440, 104);

    lblIconoEuro = new QLabel(cajaPremio);
    lblIconoEuro->setGeometry(16, 14, 76, 76);
    lblIconoEuro->setStyleSheet("background: transparent;");
    QPixmap icono(QString::fromUtf8(Config::EURODOLARES_ICONO_RUTA));
    if (Config::EURODOLARES_USAR_ICONO && !icono.isNull()) {
        lblIconoEuro->setPixmap(icono.scaled(lblIconoEuro->size(), Qt::KeepAspectRatio,
                                             Qt::SmoothTransformation));
    } else {
        lblIconoEuro->hide();            // sin icono: solo se muestra el texto
    }

    lblPremio = new QLabel(cajaPremio);
    lblPremio->setObjectName("premio");
    lblPremio->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    if (lblIconoEuro->isHidden()) {
        lblPremio->setGeometry(20, 12, 320, 48);
    } else {
        lblPremio->setGeometry(108, 12, 320, 48);
    }

    lblSaldo = new QLabel(cajaPremio);
    lblSaldo->setObjectName("saldo");
    lblSaldo->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    if (lblIconoEuro->isHidden()) {
        lblSaldo->setGeometry(20, 62, 320, 28);
    } else {
        lblSaldo->setGeometry(108, 62, 320, 28);
    }

    premioObjetivo = 0;
    premioActual = 0;
    pasoPremio = 1;
    saldoInicial = 0;
    timerPremio = new QTimer(this);
    connect(timerPremio, &QTimer::timeout, this, &WinScreen::avanzarPremio);

    btnSiguiente = new QPushButton("Siguiente nivel", this);
    SkinBoton::aplicar(btnSiguiente);
    btnRepetir = new QPushButton("Repetir nivel", this);
    SkinBoton::aplicar(btnRepetir);
    btnRepetir->setObjectName("secundario");
    btnMapa = new QPushButton("Volver al mapa", this);
    SkinBoton::aplicarRegreso(btnMapa);
    btnMapa->setObjectName("secundario");

    btnSiguiente->setGeometry(105, 550, 190, 46);
    btnRepetir->setGeometry(315, 550, 190, 46);
    btnMapa->setGeometry(525, 550, 190, 46);

    connect(btnSiguiente, &QPushButton::clicked, this, &WinScreen::siguienteNivelClicked);
    connect(btnRepetir, &QPushButton::clicked, this, &WinScreen::repetirClicked);
    connect(btnMapa, &QPushButton::clicked, this, &WinScreen::mapaClicked);
}

void WinScreen::mostrarResultado(int nivel, int puntos, int tiempoUsadoS, bool haySiguiente,
                                 int premioEuroDolares, int saldoEuroDolares,
                                 int estrellas, int bonoTiempo, int bonoVidas)
{
    lblTitulo->setText(QString("¡NIVEL %1 COMPLETADO!").arg(nivel));
    lblDatos->setText(QString("%1   •   Puntaje: %2   •   Tiempo: %3")
                          .arg(nombreDeNivel(nivel)).arg(puntos).arg(formatearTiempo(tiempoUsadoS)));

    estrellasWidget->mostrar(estrellas);
    lblDesglose->setText(QString("Ladrillos: %1   •   Bono de tiempo: %2   •   Bono de vidas: %3")
                             .arg(puntos - bonoTiempo - bonoVidas).arg(bonoTiempo).arg(bonoVidas));

    // Arranca la animacion: de 0 hasta el premio en ~1 segundo
    saldoInicial = saldoEuroDolares - premioEuroDolares;
    premioObjetivo = premioEuroDolares;
    premioActual = 0;
    pasoPremio = (premioObjetivo + 39) / 40;     // 40 pasos (redondeado hacia arriba)
    if (pasoPremio < 1) {
        pasoPremio = 1;
    }
    actualizarTextosPremio();
    timerPremio->start(25);
    btnSiguiente->setEnabled(haySiguiente);   // en el ultimo nivel no hay siguiente
}

// Un paso de la animacion: sube el premio y el total de la cuenta al mismo tiempo.
void WinScreen::avanzarPremio()
{
    premioActual += pasoPremio;
    if (premioActual >= premioObjetivo) {
        premioActual = premioObjetivo;
        timerPremio->stop();
    }
    actualizarTextosPremio();
}

void WinScreen::actualizarTextosPremio()
{
    const bool conIcono = !lblIconoEuro->isHidden();
    const QString nombre = QString::fromUtf8(Config::EURODOLARES_NOMBRE);

    if (conIcono) {
        lblPremio->setText(QString("+ %1").arg(premioActual));
    } else {
        lblPremio->setText(QString("+ %1 %2").arg(premioActual).arg(nombre));
    }
    lblSaldo->setText(QString("Total en tu cuenta: %1").arg(saldoInicial + premioActual));
}

void WinScreen::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    if (!fondo.isNull()) {
        painter.drawPixmap(rect(), fondo);
    }
}
