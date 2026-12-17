#include "efectossonido.h"
#include "libretutscreen.h"
#include "skinboton.h"
#include "configjuego.h"
#include <QLabel>
#include <QPushButton>
#include <QPainter>
#include <QFrame>
#include <initializer_list>
namespace {
const char *const textos[] = {
    "¡Hola! Puedes llamarme Gabs. Bienvenido a nuestra sala de entrenamiento.",
    "Aquí puedes entrenar tus habilidades antes de salir a las calles y enfrentarte a los bloques corporativos en las misiones.",
    "Todo lo que ves son simulaciones. Usamos unos hologramas que les robamos a las corporaciones. ¡Aquí puedes practicar sin salir a las calles!",
    "También puedes ganar EuroDólares rápidamente: cada escenario superado te da %1 monedas.",
    "Tu racha empieza en cero. Cada simulación que completas suma uno a tu racha y te lleva a la siguiente ronda.",
    "Cuanto más alta sea tu racha, mayor será la dificultad. Prepárate para nuevos patrones y desafíos.",
    "Hay eventos sorpresa y secretos que solo aparecen aquí. ¡No te voy a arruinar la sorpresa!",
    "¡Mucha suerte! Confío en tus habilidades. Diviértete y supera tu propia racha. ¡Nos vemos!"
};
constexpr int total = sizeof(textos)/sizeof(textos[0]);
}
LibreTutScreen::LibreTutScreen(QWidget *parent) : QWidget(parent), fondo(":/images/libreTut.png") {
    setFixedSize(820, 620);
    personaje = new QLabel(this);
    personaje->setGeometry(-45, 220, 390, 400);
    personaje->setAlignment(Qt::AlignBottom | Qt::AlignHCenter);
    personaje->setStyleSheet("background: transparent;");
    QFrame *panel = new QFrame(this);
    panel->setGeometry(295, 365, 505, 235);
    panel->setObjectName("panelGabs");
    panel->setStyleSheet("QFrame#panelGabs { background-color: rgba(6, 10, 27, 235); border: 2px solid #00e5ff; border-radius: 12px; }");
    auto *nombre = new QLabel("Gabs", panel);
    nombre->setGeometry(18, 12, 355, 26);
    nombre->setStyleSheet("color: #ff69b9; font-size: 17px; font-weight: bold; background: transparent;");
    contador = new QLabel(panel);
    contador->setGeometry(405, 12, 78, 26);
    contador->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    contador->setStyleSheet("color: #00e5ff; background: transparent; font-size: 14px;");
    dialogo = new QLabel(panel);
    dialogo->setGeometry(18, 45, 469, 120);
    dialogo->setWordWrap(true);
    dialogo->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    dialogo->setStyleSheet("color: white; background: transparent; font-size: 19px;");
    auto *saltar = new QPushButton("Saltar introducción", panel);
    siguiente = new QPushButton("Siguiente", panel);
    saltar->setGeometry(18, 180, 210, 40);
    siguiente->setGeometry(267, 180, 220, 40);
    for (auto *b : {saltar, siguiente}) {
        b->setCursor(Qt::PointingHandCursor);
        b->setStyleSheet("font-size: 15px; font-weight: bold;");
    }
    SkinBoton::aplicarRegreso(saltar);
    SkinBoton::aplicar(siguiente);
    connect(saltar, &QPushButton::clicked, this, &LibreTutScreen::terminada);
    connect(siguiente, &QPushButton::clicked, this, [this] {
        if (paso + 1 == total) emit terminada();
        else { ++paso; mostrar(); EfectosSonido::dialogo(); }
    });
    paso = 0; mostrar();
}
void LibreTutScreen::iniciar() { paso = 0; mostrar(); EfectosSonido::dialogo(); }
void LibreTutScreen::mostrar() {
    int pose = (paso % 2 + 1);
    if (paso == total - 1) {
        pose = 3;
    }
    QPixmap imagen(QString(":/images/gabs%1.png").arg(pose));
    personaje->setPixmap(imagen.scaled(personaje->size(), Qt::KeepAspectRatio, Qt::FastTransformation));
    QString texto = QString::fromUtf8(textos[paso]);
    if (paso == 3) texto = texto.arg(Config::LIBRE_EURODOLARES_POR_ESCENARIO);
    dialogo->setText(texto);
    contador->setText(QString("%1 / %2").arg(paso + 1).arg(total));
    if (paso == total - 1) {
        siguiente->setText("¡Empezar!");
    } else {
        siguiente->setText("Siguiente");
    }
}
void LibreTutScreen::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.fillRect(rect(), Qt::black);
    p.drawPixmap(rect(), fondo);
}
