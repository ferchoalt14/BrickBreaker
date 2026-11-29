#include "winscreen.h"
#include "resultado.h"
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
        "QLabel#premio { color: #ffd24a; font-size: 26px; font-weight: bold; }"
        "QLabel#saldo { color: #b9c2e6; font-size: 16px; }"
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
    lblTitulo->setGeometry(0, 28, 820, 60);

    lblDatos = new QLabel(this);
    lblDatos->setAlignment(Qt::AlignCenter);
    lblDatos->setGeometry(0, 92, 820, 34);

    // Premio de EuroDolares (RichText por si se activa el icono en configjuego.h)
    lblPremio = new QLabel(this);
    lblPremio->setObjectName("premio");
    lblPremio->setTextFormat(Qt::RichText);
    lblPremio->setAlignment(Qt::AlignCenter);
    lblPremio->setGeometry(0, 132, 820, 40);

    lblSaldo = new QLabel(this);
    lblSaldo->setObjectName("saldo");
    lblSaldo->setTextFormat(Qt::RichText);
    lblSaldo->setAlignment(Qt::AlignCenter);
    lblSaldo->setGeometry(0, 172, 820, 28);

    btnSiguiente = new QPushButton("Siguiente nivel", this);
    btnRepetir = new QPushButton("Repetir nivel", this);
    btnRepetir->setObjectName("secundario");
    btnMapa = new QPushButton("Volver al mapa", this);
    btnMapa->setObjectName("secundario");

    btnSiguiente->setGeometry(105, 550, 190, 46);
    btnRepetir->setGeometry(315, 550, 190, 46);
    btnMapa->setGeometry(525, 550, 190, 46);

    connect(btnSiguiente, &QPushButton::clicked, this, &WinScreen::siguienteNivelClicked);
    connect(btnRepetir, &QPushButton::clicked, this, &WinScreen::repetirClicked);
    connect(btnMapa, &QPushButton::clicked, this, &WinScreen::mapaClicked);
}

void WinScreen::mostrarResultado(int nivel, int puntos, int tiempoUsadoS, bool haySiguiente,
                                 int premioEuroDolares, int saldoEuroDolares)
{
    lblTitulo->setText(QString("¡NIVEL %1 COMPLETADO!").arg(nivel));
    lblDatos->setText(QString("%1   •   Puntaje: %2   •   Tiempo: %3")
                          .arg(nombreDeNivel(nivel)).arg(puntos).arg(formatearTiempo(tiempoUsadoS)));
    lblPremio->setText("+ " + textoEuroDolares(premioEuroDolares));
    lblSaldo->setText("Total en tu cuenta: " + textoEuroDolares(saldoEuroDolares));
    btnSiguiente->setEnabled(haySiguiente);   // en el ultimo nivel no hay siguiente
}

void WinScreen::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    if (!fondo.isNull()) {
        painter.drawPixmap(rect(), fondo);
    }
}
