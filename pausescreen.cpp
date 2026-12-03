#include "skinboton.h"
#include "pausescreen.h"
#include "resultado.h"
#include <QFrame>
#include <QPainter>
#include <QVBoxLayout>

PauseScreen::PauseScreen(QWidget *parent) : QWidget(parent)
{
    fondo = QPixmap(":/images/basicScreen.jpg");
    setFixedSize(820, 620);
    setFocusPolicy(Qt::NoFocus);     // el teclado (Escape) sigue en la vista del juego
    construirInterfaz();
}

void PauseScreen::construirInterfaz()
{
    // Mismo estilo que el menu principal, para que se vea como parte del juego
    setStyleSheet(
        "QFrame#panel { background-color: rgba(0, 0, 0, 220);"
        "  border: 2px solid #00e5ff; border-radius: 14px; }"
        "QLabel { background: transparent; color: #e8f6ff; font-size: 14px; }"
        "QLabel#titulo { color: #00e5ff; font-size: 28px; font-weight: bold; }"
        "QLabel#nivel { color: #ffd24a; font-size: 15px; font-weight: bold; }"
        "QLabel#pista { color: #8a93b5; font-size: 12px; }"
        "QPushButton { background-color: #7a3cff; color: white; border: none;"
        "  border-radius: 8px; font-size: 16px; font-weight: bold; }"
        "QPushButton:hover { background-color: #9a63ff; }"
        "QPushButton#secundario { background-color: #1b2150; border: 2px solid #ff3c8e; }"
        "QPushButton#secundario:hover { background-color: #ff3c8e; }"
    );

    QVBoxLayout *externo = new QVBoxLayout(this);
    externo->setContentsMargins(0, 0, 0, 0);

    QFrame *panel = new QFrame(this);
    panel->setObjectName("panel");
    panel->setFixedWidth(360);

    QVBoxLayout *layout = new QVBoxLayout(panel);
    layout->setContentsMargins(40, 28, 40, 24);
    layout->setSpacing(14);

    QLabel *titulo = new QLabel("PAUSA", panel);
    titulo->setObjectName("titulo");
    titulo->setAlignment(Qt::AlignCenter);

    lblNivel = new QLabel(panel);
    lblNivel->setObjectName("nivel");
    lblNivel->setAlignment(Qt::AlignCenter);
    lblNivel->setWordWrap(true);

    btnContinuar = new QPushButton("Continuar", panel);
    SkinBoton::aplicar(btnContinuar);
    btnReiniciar = new QPushButton("Reiniciar nivel", panel);
    SkinBoton::aplicar(btnReiniciar);
    btnMapa = new QPushButton("Volver al mapa", panel);
    SkinBoton::aplicarRegreso(btnMapa);
    btnMapa->setObjectName("secundario");

    QPushButton *botones[3] = { btnContinuar, btnReiniciar, btnMapa };
    for (int i = 0; i < 3; ++i) {
        botones[i]->setFixedHeight(46);
        botones[i]->setFocusPolicy(Qt::NoFocus);
        botones[i]->setCursor(Qt::PointingHandCursor);
    }

    QLabel *pista = new QLabel("Esc para continuar", panel);
    pista->setObjectName("pista");
    pista->setAlignment(Qt::AlignCenter);

    layout->addWidget(titulo);
    layout->addWidget(lblNivel);
    layout->addSpacing(6);
    layout->addWidget(btnContinuar);
    layout->addWidget(btnReiniciar);
    layout->addWidget(btnMapa);
    layout->addWidget(pista);

    externo->addStretch();
    externo->addWidget(panel, 0, Qt::AlignHCenter);
    externo->addStretch();

    connect(btnContinuar, &QPushButton::clicked, this, &PauseScreen::continuarClicked);
    connect(btnReiniciar, &QPushButton::clicked, this, &PauseScreen::reiniciarClicked);
    connect(btnMapa, &QPushButton::clicked, this, &PauseScreen::mapaClicked);
}

void PauseScreen::setNivel(int nivel)
{
    lblNivel->setText(QString("Nivel %1 \u2022 %2").arg(nivel).arg(nombreDeNivel(nivel)));
}

void PauseScreen::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    if (!fondo.isNull()) {
        painter.drawPixmap(rect(), fondo);
    }
}
