#include "skinboton.h"
#include "pausescreen.h"
#include "resultado.h"
#include <QFrame>
#include <QPainter>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSignalBlocker>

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
    panel->setFixedWidth(410);

    QVBoxLayout *layout = new QVBoxLayout(panel);
    layout->setContentsMargins(40, 28, 40, 24);
    layout->setSpacing(14);

    titulo = new QLabel("PAUSA", panel);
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

    btnConfig = new QPushButton("Configuración", panel);
    SkinBoton::aplicar(btnConfig);

    QPushButton *botones[4] = { btnContinuar, btnReiniciar, btnConfig, btnMapa };
    for (int i = 0; i < 4; ++i) {
        botones[i]->setFixedHeight(46);
        botones[i]->setFocusPolicy(Qt::NoFocus);
        botones[i]->setCursor(Qt::PointingHandCursor);
    }

    pista = new QLabel("Esc para continuar", panel);
    pista->setObjectName("pista");
    pista->setAlignment(Qt::AlignCenter);

    layout->addWidget(titulo);
    layout->addWidget(lblNivel);
    layout->addSpacing(6);
    layout->addWidget(btnContinuar);
    layout->addWidget(btnReiniciar);
    layout->addWidget(btnConfig);
    layout->addWidget(btnMapa);
    sonidoPanel = new QWidget(panel);
    auto *sonidoLayout = new QVBoxLayout(sonidoPanel);
    sonidoLayout->setContentsMargins(0, 0, 0, 0);
    sonidoLayout->setSpacing(12);
    auto crearVolumen = [&](const QString &nombre, QSlider *&slider, QLabel *&pct) {
        auto *etiqueta = new QLabel(nombre, sonidoPanel);
        sonidoLayout->addWidget(etiqueta);
        auto *fila = new QHBoxLayout;
        slider = new QSlider(Qt::Horizontal, sonidoPanel);
        slider->setRange(0, 100);
        slider->setFocusPolicy(Qt::NoFocus);
        slider->setCursor(Qt::PointingHandCursor);
        slider->setStyleSheet("QSlider::groove:horizontal { height: 8px; background: #283052; border-radius: 4px; }"
                              "QSlider::sub-page:horizontal { background: #00e5ff; border-radius: 4px; }"
                              "QSlider::handle:horizontal { background: #ff3c8e; width: 18px; margin: -5px 0; border-radius: 9px; }");
        pct = new QLabel("0%", sonidoPanel);
        pct->setFixedWidth(48);
        fila->addWidget(slider, 1);
        fila->addWidget(pct);
        sonidoLayout->addLayout(fila);
    };
    crearVolumen("Volumen de música", sliderMusica, pctMusica);
    crearVolumen("Volumen de efectos", sliderEfectos, pctEfectos);
    auto *volver = new QPushButton("Volver a pausa", sonidoPanel);
    SkinBoton::aplicarRegreso(volver);
    volver->setFixedHeight(46);
    volver->setFocusPolicy(Qt::NoFocus);
    volver->setCursor(Qt::PointingHandCursor);
    sonidoLayout->addWidget(volver);
    layout->addWidget(sonidoPanel);
    sonidoPanel->hide();
    connect(btnConfig, &QPushButton::clicked, this, [this]() { mostrarConfiguracion(true); });
    connect(volver, &QPushButton::clicked, this, [this]() { mostrarConfiguracion(false); });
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

void PauseScreen::enlazarAjustes(AjustesSonido *nuevos)
{
    ajustes = nuevos;
    connect(sliderMusica, &QSlider::valueChanged, ajustes, &AjustesSonido::setVolumenMusica);
    connect(sliderEfectos, &QSlider::valueChanged, ajustes, &AjustesSonido::setVolumenEfectos);
    connect(ajustes, &AjustesSonido::cambiado, this, &PauseScreen::sincronizarSonido);
    sincronizarSonido();
}

void PauseScreen::sincronizarSonido()
{
    if (!ajustes) return;
    QSignalBlocker b1(sliderMusica), b2(sliderEfectos);
    sliderMusica->setValue(ajustes->volumenMusica());
    sliderEfectos->setValue(ajustes->volumenEfectos());
    pctMusica->setText(QString("%1%").arg(ajustes->volumenMusica()));
    pctEfectos->setText(QString("%1%").arg(ajustes->volumenEfectos()));
}

void PauseScreen::mostrarConfiguracion(bool abierta)
{
    sonidoPanel->setVisible(abierta);
    btnContinuar->setVisible(!abierta);
    btnReiniciar->setVisible(!abierta);
    btnMapa->setVisible(!abierta);
    btnConfig->setVisible(!abierta);
    if (abierta) {
        titulo->setText("CONFIGURACIÓN");
    } else {
        titulo->setText("PAUSA");
    }
    if (abierta) {
        pista->setText("Esc para volver a pausa");
    } else {
        pista->setText("Esc para continuar");
    }
    if (abierta) sincronizarSonido();
}
