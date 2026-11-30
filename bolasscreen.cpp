#include "bolasscreen.h"
#include <QPainter>

BolasScreen::BolasScreen(QWidget *parent) : QWidget(parent)
{
    fondo = QPixmap(":/images/ballsScreen.png");
    setFixedSize(820, 620);
    construirInterfaz();
}

void BolasScreen::construirInterfaz()
{
    setStyleSheet(
        "QLabel#saldo { background-color: rgba(6, 8, 28, 200); color: #ffd24a; font-size: 16px;"
        "  font-weight: bold; border: 1px solid rgba(255, 210, 74, 150); border-radius: 10px; padding: 6px 14px; }"
        "QLabel#proximamente { background-color: rgba(6, 8, 28, 200); color: #e8f6ff; font-size: 15px;"
        "  border: 1px solid rgba(0, 229, 255, 130); border-radius: 10px; padding: 8px 16px; }"
        "QPushButton { background-color: #7a3cff; color: white; border: none;"
        "  border-radius: 8px; font-size: 16px; font-weight: bold; }"
        "QPushButton:hover { background-color: #9a63ff; }"
    );

    // Saldo arriba a la derecha
    lblSaldo = new QLabel(this);
    lblSaldo->setObjectName("saldo");
    lblSaldo->setAlignment(Qt::AlignCenter);
    lblSaldo->setGeometry(580, 16, 224, 40);

    // Letrero de la tienda (sobre el piso del taller)
    QLabel *lblProx = new QLabel("Tienda de bolas: próximamente", this);
    lblProx->setObjectName("proximamente");
    lblProx->setAlignment(Qt::AlignCenter);
    lblProx->setGeometry(270, 470, 340, 44);

    btnVolver = new QPushButton("Volver al perfil", this);
    btnVolver->setFixedSize(200, 42);
    btnVolver->move(340, 540);
    btnVolver->setCursor(Qt::PointingHandCursor);
    connect(btnVolver, &QPushButton::clicked, this, &BolasScreen::volverClicked);
}

void BolasScreen::actualizar(int euroDolares)
{
    lblSaldo->setText(QString("EuroDolares: %1").arg(euroDolares));
}

void BolasScreen::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    if (!fondo.isNull()) {
        painter.drawPixmap(rect(), fondo);
    }
}
