#include "skinboton.h"
#include "mapscreen.h"
#include "configjuego.h"
#include "resultado.h"
#include <QPainter>

namespace {
    // Posicion (esquina izquierda) de cada circulo del fondo levelsScreen
    const int POS_X[6] = { 86, 211, 329, 442, 561, 678 };
    const int POS_Y = 288;
    const int ANCHO_CIRCULO = 71;
    const int ALTO_CIRCULO = 94;

    QString estiloCirculo(const QString &fondo, const QString &texto, const QString &borde,
                          const QString &hover, int tamanoFuente)
    {
        return QString("QPushButton { background-color: %1; color: %2; border: 3px solid %3;"
                       "  border-radius: 35px; font-size: %5px; font-weight: bold; }"
                       "QPushButton:hover { background-color: %4; }"
                       "QPushButton:disabled { background-color: %1; color: %2; border: 3px solid %3; }")
            .arg(fondo, texto, borde, hover).arg(tamanoFuente);
    }
}

MapScreen::MapScreen(QWidget *parent) : QWidget(parent)
{
    fondo = QPixmap(":/images/levelsScreen.jpg");
    setFixedSize(820, 620);

    setStyleSheet(
        "QPushButton#volver { background-color: rgba(0, 0, 0, 220); color: white;"
        "  border: 2px solid #ff3c8e; border-radius: 8px;"
        "  font-size: 14px; font-weight: bold; }"
        "QPushButton#volver:hover { background-color: #ff3c8e; }"
        "QPushButton#libre { background-color: rgba(0, 0, 0, 220); color: white;"
        "  border: 2px solid #ffd24a; border-radius: 8px;"
        "  font-size: 14px; font-weight: bold; }"
        "QPushButton#libre:hover { background-color: #ffd24a; color: black; }"
    );

    for (int i = 0; i < TOTAL_CIRCULOS; ++i) {
        // Boton encima del circulo de la imagen
        botones[i] = new QPushButton(QString::number(i + 1), this);
        botones[i]->setFixedSize(ANCHO_CIRCULO, ALTO_CIRCULO);
        botones[i]->move(POS_X[i], POS_Y);

        // Nombre del nivel debajo del circulo (puede ocupar dos renglones)
        etiquetas[i] = new QLabel(nombreDeNivel(i + 1), this);
        etiquetas[i]->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
        etiquetas[i]->setWordWrap(true);
        etiquetas[i]->setFixedSize(116, 36);
        etiquetas[i]->move(POS_X[i] + ANCHO_CIRCULO / 2 - 58, 390);

        estrellasReq[i] = new QLabel(QString("0 / %1 ⭐").arg(Config::estrellasParaNivel(i+1)),this);
        estrellasReq[i]->setAlignment(Qt::AlignCenter);
        estrellasReq[i]->setFixedSize(116, 20);
        estrellasReq[i]->move(POS_X[i] + ANCHO_CIRCULO / 2 - 58, 409);

        // Estado del nivel, mas abajo
        estados[i] = new QLabel(this);
        estados[i]->setAlignment(Qt::AlignCenter);
        estados[i]->setFixedSize(116, 20);
        estados[i]->move(POS_X[i] + ANCHO_CIRCULO / 2 - 58, 428);

        connect(botones[i], &QPushButton::clicked, this, [this, i]() {
            emit jugarNivelClicked(i + 1);
        });
    }

    btnVolver = new QPushButton("Volver al menú", this);
    SkinBoton::aplicarRegreso(btnVolver);
    btnVolver->setObjectName("volver");
    btnVolver->setFixedSize(190, 40);
    btnVolver->move(820 / 2 + 10, 495);
    connect(btnVolver, &QPushButton::clicked, this, &MapScreen::volverClicked);

    btnLibre = new QPushButton("Modo libre", this);
    SkinBoton::aplicar(btnLibre);
    btnLibre->setObjectName("libre");
    btnLibre->setFixedSize(190, 40);
    btnLibre->move(820 / 2 - 190 - 10, 495);
    btnLibre->setCursor(Qt::PointingHandCursor);
    connect(btnLibre, &QPushButton::clicked, this, &MapScreen::modoLibreClicked);

    actualizar(0, 0);
}

// >>> REPISA DEL MAPA: aqui se decide que circulos estan bloqueados.
// Regla actual: el nivel N se abre al superar el N-1 (el 1 siempre esta abierto).
void MapScreen::actualizar(int nivelesCompletados, int estrellasActuales, bool devModo)
{
    for (int i = 0; i < TOTAL_CIRCULOS; ++i) {
        int nivel = i + 1;
        estrellasReq[i]->setText(QString("%1 / %2 ⭐").arg(estrellasActuales).arg(Config::estrellasParaNivel(nivel)));

        if (nivel > Config::NIVELES_DISPONIBLES) {
            aplicarEstado(i, Estado::Bloqueado, "Próximamente");
        } else if (nivel <= nivelesCompletados) {
            aplicarEstado(i, Estado::Completado, "Repetir");
        } else if ((nivel == nivelesCompletados + 1) && estrellasActuales >= Config::estrellasParaNivel(nivel) || (Config::DEV_MODO_DISPONIBLE && devModo)) {
            aplicarEstado(i, Estado::Disponible, "Jugar");
        } else {
            aplicarEstado(i, Estado::Bloqueado, "Bloqueado");
        }
    }
}

// >>> REPISA DE ESTILOS: colores de cada estado del circulo.
void MapScreen::aplicarEstado(int indice, Estado estado, const QString &textoEstado)
{
    QPushButton *boton = botones[indice];
    QLabel *etiqueta = etiquetas[indice];
    QLabel *estadoEtiqueta = estados[indice];
    QString colorTexto;

    switch (estado) {
    case Estado::Disponible:
        boton->setEnabled(true);
        boton->setText(QString::number(indice + 1));
        boton->setCursor(Qt::PointingHandCursor);
        boton->setStyleSheet(estiloCirculo("#16813d", "#e8f6ff", "#5cff9d",
                                           "#21a852", 30));
        colorTexto = "#5cff9d";
        break;
    case Estado::Completado:
        boton->setEnabled(true);
        boton->setText(QString::number(indice + 1));
        boton->setCursor(Qt::PointingHandCursor);
        boton->setStyleSheet(estiloCirculo("#16813d", "#e8fff3", "#5cff9d",
                                           "#21a852", 30));
        colorTexto = "#5cff9d";
        break;
    case Estado::Bloqueado:
        boton->setEnabled(false);
        boton->setText(QString::number(indice + 1));   // sin candado: solo el numero apagado
        boton->setCursor(Qt::ArrowCursor);
        boton->setStyleSheet(estiloCirculo("#a32032", "#ffdddd", "#ff5364",
                                           "#a32032", 24));
        colorTexto = "#ffdddd";
        break;
    }



    etiqueta->setStyleSheet(QString("QLabel { background: transparent; color: %1;"
                                    " font-size: 12px; font-weight: bold; }").arg(colorTexto));
    estadoEtiqueta->setText(textoEstado);
    estadoEtiqueta->setStyleSheet(QString("QLabel { background: transparent; color: %1;"
                                          " font-size: 11px; }").arg(colorTexto));
}

void MapScreen::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    if (!fondo.isNull()) {
        painter.drawPixmap(rect(), fondo);
    }
}
