#include "skinboton.h"
#include "menuscreen.h"
#include <QPainter>
#include <QFrame>
#include <QVBoxLayout>
#include <QFont>
#include <QFontMetrics>

MenuScreen::MenuScreen(QWidget *parent) : QWidget(parent)
{
    fondo = QPixmap(":/images/menuScreen.jpg");
    setFixedSize(820, 620);
    construirInterfaz();
}

void MenuScreen::construirInterfaz()
{
    setStyleSheet(
        "QFrame#panel { background-color: rgba(0, 0, 0, 220);"
        "  border: 2px solid #00e5ff; border-radius: 14px; }"
        "QLabel { background: transparent; color: #e8f6ff; font-size: 14px; }"
        "QLabel#titulo { color: #00e5ff; font-size: 24px; font-weight: bold; }"
        "QPushButton { background-color: #7a3cff; color: white; border: none;"
        "  border-radius: 8px; font-size: 16px; font-weight: bold; }"
        "QPushButton:hover { background-color: #9a63ff; }"
        "QPushButton#cerrar { background-color: #1b2150; border: 2px solid #ff3c8e; }"
        "QPushButton#cerrar:hover { background-color: #ff3c8e; }"
    );

    QVBoxLayout *externo = new QVBoxLayout(this);
    externo->setContentsMargins(0, 0, 0, 0);

    QFrame *panel = new QFrame(this);
    panel->setObjectName("panel");
    panel->setFixedWidth(500);      // ancho de sobra para nombres de usuario largos

    QVBoxLayout *layout = new QVBoxLayout(panel);
    layout->setContentsMargins(50, 28, 50, 28);
    layout->setSpacing(14);

    lblTitulo = new QLabel("Menú principal", panel);
    lblTitulo->setObjectName("titulo");
    lblTitulo->setAlignment(Qt::AlignCenter);
    lblTitulo->setMinimumHeight(40);

    btnMapa = new QPushButton("Mapa de misiones", panel);
    SkinBoton::aplicar(btnMapa);
    btnRanking = new QPushButton("Tabla de posiciones", panel);
    SkinBoton::aplicar(btnRanking);
    btnConfiguracion = new QPushButton("Configuración", panel);
    SkinBoton::aplicar(btnConfiguracion);
    btnPerfil = new QPushButton("Perfil", panel);
    SkinBoton::aplicar(btnPerfil);
    btnGaleria = new QPushButton("Galería de Arte", panel);
    SkinBoton::aplicar(btnGaleria);
    btnCerrarSesion = new QPushButton("Cerrar sesión", panel);
    SkinBoton::aplicarRegreso(btnCerrarSesion);
    btnCerrarSesion->setObjectName("cerrar");

    QPushButton *botones[6] = { btnMapa, btnRanking, btnConfiguracion, btnPerfil, btnGaleria, btnCerrarSesion };
    for (int i = 0; i < 6; ++i) {
        botones[i]->setFixedHeight(46);
    }

    lblMensaje = new QLabel(panel);
    lblMensaje->setAlignment(Qt::AlignCenter);
    lblMensaje->setMinimumHeight(20);

    layout->addWidget(lblTitulo);
    layout->addSpacing(6);
    layout->addWidget(btnMapa);
    layout->addWidget(btnRanking);
    layout->addWidget(btnConfiguracion);
    layout->addWidget(btnPerfil);
    layout->addWidget(btnGaleria);
    layout->addWidget(btnCerrarSesion);
    layout->addWidget(lblMensaje);

    externo->addStretch();
    externo->addWidget(panel, 0, Qt::AlignHCenter);
    externo->addStretch();

    connect(btnMapa, &QPushButton::clicked, this, &MenuScreen::mapaClicked);
    connect(btnCerrarSesion, &QPushButton::clicked, this, &MenuScreen::cerrarSesionClicked);

    connect(btnRanking, &QPushButton::clicked, this, &MenuScreen::rankingClicked);
    connect(btnConfiguracion, &QPushButton::clicked, this, &MenuScreen::configuracionClicked);
    connect(btnPerfil, &QPushButton::clicked, this, &MenuScreen::perfilClicked);
    connect(btnGaleria, &QPushButton::clicked, this, &MenuScreen::galeriaClicked);
}

void MenuScreen::setUsuario(const QString &usuario)
{
    // Ancho disponible para el titulo (el panel mide 500 y los margenes laterales suman 100)
    const int anchoDisponible = 500 - 100;
    const QString completo = "Bienvenido, " + usuario;

    // Si el nombre es largo se achica la letra (de 24 a 14 px) hasta que quepa en una linea.
    int tam = 24;
    QFont fuente = lblTitulo->font();
    fuente.setBold(true);
    for (; tam > 14; --tam) {
        fuente.setPixelSize(tam);
        if (QFontMetrics(fuente).horizontalAdvance(completo) <= anchoDisponible) {
            break;
        }
    }
    fuente.setPixelSize(tam);
    lblTitulo->setStyleSheet(QString("QLabel#titulo { color: #00e5ff; font-size: %1px; font-weight: bold; }").arg(tam));

    // Si aun asi no cabe, se corta con "..." y el nombre completo queda en el tooltip.
    lblTitulo->setText(QFontMetrics(fuente).elidedText(completo, Qt::ElideRight, anchoDisponible));
    lblTitulo->setToolTip(completo);
    lblMensaje->clear();
}

void MenuScreen::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    if (!fondo.isNull()) {
        painter.drawPixmap(rect(), fondo);
    }
}
