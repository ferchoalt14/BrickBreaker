#include "skinboton.h"
#include "losescreen.h"
#include <QPainter>

LoseScreen::LoseScreen(QWidget *parent) : QWidget(parent)
{
    fondo = QPixmap(":/images/loseScreen.jpg");
    setFixedSize(820, 620);
    construirInterfaz();
}

void LoseScreen::construirInterfaz()
{
    setStyleSheet(
        "QLabel { background: transparent; color: #e8f6ff; font-size: 20px; }"
        "QLabel#titulo { color: #ff3c8e; font-size: 36px; font-weight: bold; }"
        "QLabel#datos { color: #b9c2e6; font-size: 18px; }"
        "QPushButton { background-color: #7a3cff; color: white; border: none;"
        "  border-radius: 8px; font-size: 15px; font-weight: bold; }"
        "QPushButton:hover { background-color: #9a63ff; }"
        "QPushButton#secundario { background-color: #1b2150; border: 2px solid #ff3c8e; }"
        "QPushButton#secundario:hover { background-color: #ff3c8e; }"
    );

    lblTitulo = new QLabel(this);
    lblTitulo->setObjectName("titulo");
    lblTitulo->setAlignment(Qt::AlignCenter);
    lblTitulo->setGeometry(0, 28, 820, 60);

    lblMotivo = new QLabel(this);
    lblMotivo->setAlignment(Qt::AlignCenter);
    lblMotivo->setGeometry(0, 92, 820, 32);

    lblDatos = new QLabel(this);
    lblDatos->setObjectName("datos");
    lblDatos->setAlignment(Qt::AlignCenter);
    lblDatos->setGeometry(0, 126, 820, 30);

    btnReintentar = new QPushButton("Reintentar", this);
    SkinBoton::aplicar(btnReintentar);
    btnMapa = new QPushButton("Volver al mapa", this);
    SkinBoton::aplicarRegreso(btnMapa);
    btnMapa->setObjectName("secundario");

    btnReintentar->setGeometry(210, 550, 190, 46);
    btnMapa->setGeometry(420, 550, 190, 46);

    connect(btnReintentar, &QPushButton::clicked, this, &LoseScreen::reintentarClicked);
    connect(btnMapa, &QPushButton::clicked, this, &LoseScreen::mapaClicked);
}

void LoseScreen::mostrarResultado(int nivel, RazonDerrota razon, int bloquesFaltantes, int puntos)
{
    lblTitulo->setText(QString("NIVEL %1 FALLIDO").arg(nivel));
    lblMotivo->setText(QString("Motivo: %1").arg(textoRazon(razon)));
    lblDatos->setText(QString("Bloques restantes: %1   •   Puntaje: %2")
                          .arg(bloquesFaltantes).arg(puntos));
}

void LoseScreen::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    if (!fondo.isNull()) {
        painter.drawPixmap(rect(), fondo);
    }
}
