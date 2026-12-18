#include "skinboton.h"
#include "endingscreen.h"
#include "resultado.h"
#include "configjuego.h"
#include <QFrame>
#include <QLinearGradient>
#include <QPainter>
#include <QPolygon>
#include <QVBoxLayout>
#include <QHBoxLayout>

// >>> REPISA DEL FINAL: los textos de la pantalla final se cambian aqui.
namespace {
    const char* TITULO_FINAL  = "\xC2\xA1" "DERROCASTE A LAS MEGACORPORACIONES!";   // ¡DERROCASTE A LAS MEGACORPORACIONES!
    const char* MENSAJE_FINAL = "\xC2\xA1Synth Pedro Sula es libre ahora!";          // ¡Synth Pedro Sula es libre ahora!

    constexpr int ALTO_IMAGEN = 447;    // 820 de ancho * (1536 / 2816): la imagen se ve ENTERA, sin estirarse
}

EndingScreen::EndingScreen(QWidget *parent) : QWidget(parent)
{
    setFixedSize(820, 620);
    QPixmap original(":/images/endingScreen.jpg");
    if (!original.isNull()) {
        fondo = original.scaledToWidth(width(), Qt::SmoothTransformation);
    }
    construirInterfaz();
}

void EndingScreen::construirInterfaz()
{
    setStyleSheet(
        "QLabel { background: transparent; color: #e8f6ff; }"
        "QLabel#titulo { background-color: rgba(0, 0, 0, 170); color: #ffd24a; font-size: 26px;"
        "  font-weight: bold; border: 2px solid #ffd24a; border-radius: 10px; }"
        "QLabel#mensaje { color: #00e5ff; font-size: 26px; font-weight: bold; }"
        "QLabel#datos { color: #b9c2e6; font-size: 15px; }"
        "QFrame#cajaPremio { background-color: rgba(0, 0, 0, 190);"
        "  border: 2px solid #ffd24a; border-radius: 12px; }"
        "QLabel#premio { color: #ffd24a; font-size: 28px; font-weight: bold; }"
        "QLabel#saldo { color: #b9c2e6; font-size: 15px; }"
        "QPushButton { background-color: #7a3cff; color: white; border: none;"
        "  border-radius: 8px; font-size: 15px; font-weight: bold; }"
        "QPushButton:hover { background-color: #9a63ff; }"
        "QPushButton#secundario { background-color: #1b2150; border: 2px solid #00e5ff; }"
        "QPushButton#secundario:hover { background-color: #2a3280; }"
    );

    // Titulo sobre la imagen (parte de arriba, donde solo hay humo)
    lblTitulo = new QLabel(QString::fromUtf8(TITULO_FINAL), this);
    lblTitulo->setObjectName("titulo");
    lblTitulo->setAlignment(Qt::AlignCenter);
    lblTitulo->setGeometry(40, 12, 740, 54);

    // Panel de abajo: mensaje, datos, premio y botones
    lblMensaje = new QLabel(QString::fromUtf8(MENSAJE_FINAL), this);
    lblMensaje->setObjectName("mensaje");
    lblMensaje->setAlignment(Qt::AlignCenter);
    lblMensaje->setGeometry(0, 452, 820, 38);

    lblDatos = new QLabel(this);
    lblDatos->setObjectName("datos");
    lblDatos->setAlignment(Qt::AlignCenter);
    lblDatos->setGeometry(0, 490, 820, 24);

    QFrame *cajaPremio = new QFrame(this);
    cajaPremio->setObjectName("cajaPremio");
    cajaPremio->setGeometry(150, 518, 520, 46);

    lblIconoEuro = new QLabel(cajaPremio);
    lblIconoEuro->setGeometry(12, 5, 36, 36);
    QPixmap icono(QString::fromUtf8(Config::EURODOLARES_ICONO_RUTA));
    if (Config::EURODOLARES_USAR_ICONO && !icono.isNull()) {
        lblIconoEuro->setPixmap(icono.scaled(lblIconoEuro->size(), Qt::KeepAspectRatio,
                                             Qt::SmoothTransformation));
    } else {
        lblIconoEuro->hide();
    }
    int x0 = 58;
    if (lblIconoEuro->isHidden()) {
        x0 = 16;
    }

    lblPremio = new QLabel(cajaPremio);
    lblPremio->setObjectName("premio");
    lblPremio->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    lblPremio->setGeometry(x0, 0, 200, 46);

    lblSaldo = new QLabel(cajaPremio);
    lblSaldo->setObjectName("saldo");
    lblSaldo->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    lblSaldo->setGeometry(250, 0, 256, 46);

    premioObjetivo = 0;
    premioActual = 0;
    pasoPremio = 1;
    saldoInicial = 0;
    timerPremio = new QTimer(this);
    connect(timerPremio, &QTimer::timeout, this, &EndingScreen::avanzarPremio);


}

void EndingScreen::mostrarResultado(int nivel, int puntos, int tiempoUsadoS,
                                    int premioEuroDolares, int saldoEuroDolares)
{
    lblDatos->setText(QString("%1   \u2022   Puntaje: %2   \u2022   Tiempo: %3")
                          .arg(nombreDeNivel(nivel)).arg(puntos).arg(formatearTiempo(tiempoUsadoS)));

    saldoInicial = saldoEuroDolares - premioEuroDolares;
    premioObjetivo = premioEuroDolares;
    premioActual = 0;
    pasoPremio = (premioObjetivo + 39) / 40;      // 40 pasos (redondeado hacia arriba)
    if (pasoPremio < 1) {
        pasoPremio = 1;
    }
    actualizarTextosPremio();
    timerPremio->start(25);
}

void EndingScreen::avanzarPremio()
{
    premioActual += pasoPremio;
    if (premioActual >= premioObjetivo) {
        premioActual = premioObjetivo;
        timerPremio->stop();
    }
    actualizarTextosPremio();
}

void EndingScreen::actualizarTextosPremio()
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

void EndingScreen::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.fillRect(rect(), QColor("#07091a"));                   // panel inferior
    if (!fondo.isNull()) {
        painter.drawPixmap(0, 0, fondo);
        // El borde de abajo de la imagen se funde con el panel
        QLinearGradient fundido(0, ALTO_IMAGEN - 70, 0, ALTO_IMAGEN);
        fundido.setColorAt(0.0, QColor(7, 9, 26, 0));
        fundido.setColorAt(1.0, QColor(7, 9, 26, 255));
        painter.fillRect(QRect(0, ALTO_IMAGEN - 70, width(), 70), fundido);
    }
}


// Epilogo: usa la misma imagen de Isa que el tutorial.
IsaFinalScreen::IsaFinalScreen(QWidget *parent) : QWidget(parent)
{
    setGeometry(0, 0, 820, 620);
    setAutoFillBackground(false);
    setStyleSheet(
        "QFrame#panelIsa { background-color: rgba(8, 6, 16, 238);"
        " border: 2px solid #00e5ff; }"
        "QLabel { background: transparent; color: #e8f6ff; font-size: 15px; font-family: monospace; }"
        "QLabel#nombreIsa { background-color: #ff2bd6; color: #12000f; font-size: 15px; font-weight: bold; padding-left: 8px; }"
        "QPushButton { font-size: 15px; font-weight: bold; border-radius: 6px; }"
    );
    auto *isa = new QLabel(this);
    isa->setGeometry(8, 96, 250, 350);
    isa->setAlignment(Qt::AlignHCenter | Qt::AlignBottom);
    QPixmap original(":/images/isaFront.png");
    if (!original.isNull()) {
        isa->setPixmap(original.copy(QRect(204, 18, 222, original.height() - 18))
                          .scaled(250, 350, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
    auto *panel = new QFrame(this);
    panel->setObjectName("panelIsa");
    panel->setGeometry(270, 80, 530, 358);
    auto *layout = new QVBoxLayout(panel);
    layout->setContentsMargins(12, 10, 12, 12);
    layout->setSpacing(8);
    auto *nombre = new QLabel("ISA", panel);
    nombre->setObjectName("nombreIsa");
    nombre->setFixedHeight(23);
    auto *mensaje = new QLabel(QString::fromUtf8(
        "Lo lograste. Cuando todo parecía perdido, decidiste seguir adelante. "
        "Gracias a ti, Synth Pedro Sula tiene una nueva oportunidad.\n\n"
        "Cada muro que rompiste nos acercó a un futuro mejor. Hoy, por fin, "
        "la ciudad puede volver a soñar.\n\n"
        "En nombre de la rebelión, gracias por luchar a nuestro lado. "
        "Y de parte de todos los que hicieron posible esta aventura, gracias por jugar.\n\n"
        "Tu historia no tiene que terminar aquí. La decisión es tuya."), panel);
    mensaje->setWordWrap(true);
    mensaje->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    auto *creditos = new QPushButton("Ver créditos", panel);
    auto *continuar = new QPushButton("Continuar jugando", panel);
    creditos->setMinimumHeight(40);
    continuar->setMinimumHeight(40);
    SkinBoton::aplicar(creditos);
    SkinBoton::aplicar(continuar);
    auto *botones = new QHBoxLayout;
    botones->addWidget(creditos, 1);
    botones->addWidget(continuar, 1);
    layout->addWidget(nombre);
    layout->addWidget(mensaje, 1);
    layout->addLayout(botones);
    connect(creditos, &QPushButton::clicked, this, &IsaFinalScreen::verCreditos);
    connect(continuar, &QPushButton::clicked, this, &IsaFinalScreen::continuarJugando);
    hide();
}

void IsaFinalScreen::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    // Capa transparente: la victoria y sus recompensas siguen visibles.
    // Cola del globo, al estilo de Pops, apuntando hacia Isa.
    QPolygon cola;
    cola << QPoint(272, 151) << QPoint(272, 179) << QPoint(238, 183);
    painter.setPen(QPen(QColor("#00e5ff"), 2));
    painter.setBrush(QColor(8, 6, 16, 238));
    painter.drawPolygon(cola);
}
