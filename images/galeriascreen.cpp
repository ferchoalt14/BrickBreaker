#include "skinboton.h"
#include "galeriascreen.h"
#include "configjuego.h"
#include "resultado.h"
#include <QPainter>
#include <QPainterPath>
#include <QLinearGradient>
#include <QKeyEvent>
#include <QImage>

namespace {
    const int VENTANA_ANCHO = 820;
    const int VENTANA_ALTO  = 620;
    const int ARTE_ALTO     = 461;      // 820 x 461 = proporcion 16:9 de las ilustraciones

    // >>> REPISA DE OBRAS: titulo y descripcion de cada ilustracion (la obra N es la del nivel N).
    struct Obra {
        const char *titulo;
        const char *descripcion;
    };

    const Obra OBRAS[6] = {
        { "Barrios bajos",
          "Bajo la lluvia, el barrio se aferra a sus luces de neón. Entre la cantina Salvavida y las "
          "casas apiladas, las pancartas de la Rebelión empiezan a colgar de cada esquina." },
        { "Alcantarillas",
          "Debajo de la Municipalidad de Synth Pedro Sula, el drenaje escupe un líquido verde tóxico. "
          "Entre cajas de la Rebelión quedan tirados los restos de los robots de Altamirano Robotics." },
        { "Neo Jaragua",
          "El arco de entrada del barrio amaneció tachado con pintura roja y el puño de la Rebelión. "
          "Hay barriles ardiendo en la calle mientras los drones vigilan desde el cielo." },
        { "Centro de la ciudad",
          "Los rascacielos compiten a punta de anuncios: hospital, bancos y corporaciones. En el cartel "
          "central, la propaganda de Synth Pedro Sula tiene tachado el \"No a la Rebelión\"." },
        { "Corpo Plaza",
          "La plaza corporativa arde. Entre los letreros de neón, rebeldes y policías robóticos se "
          "enfrentan bajo el gran globo que corona el centro de la ciudad." },
        { "Torre Idiáquez",
          "El último bastión: la torre brilla en el corazón de una ciudad en crisis. Alarmas, cámaras "
          "apagadas y carteles de \"Crisis total\" anuncian que el final está cerca." },
    };

    // Version "misteriosa" de una ilustracion: se baja a muy pocos pixeles, se vuelve a subir y se oscurece.
    QPixmap hacerSilueta(const QPixmap &arte)
    {
        QImage chica = arte.toImage().scaled(32, 18, Qt::IgnoreAspectRatio, Qt::FastTransformation);
        QImage grande = chica.scaled(VENTANA_ANCHO, ARTE_ALTO, Qt::IgnoreAspectRatio, Qt::FastTransformation);
        QPixmap resultado = QPixmap::fromImage(grande);
        QPainter p(&resultado);
        p.fillRect(resultado.rect(), QColor(5, 8, 25, 175));
        return resultado;
    }

    QString estiloFlecha()
    {
        return "QPushButton { background-color: rgba(0, 0, 0, 150); color: #e8f6ff;"
               "  border: 2px solid #00e5ff; border-radius: 10px; font-size: 30px; font-weight: bold; }"
               "QPushButton:hover { background-color: rgba(0, 229, 255, 120); }"
               "QPushButton:disabled { color: #3b4468; border-color: #2a3150; background-color: rgba(0, 0, 0, 90); }";
    }
}

GaleriaScreen::GaleriaScreen(QWidget *parent) : QWidget(parent)
{
    setFixedSize(VENTANA_ANCHO, VENTANA_ALTO);
    setFocusPolicy(Qt::StrongFocus);

    for (int i = 0; i < TOTAL_OBRAS; ++i) {
        QPixmap original(QString(":/images/level%1Screen.jpg").arg(i + 1));
        if (!original.isNull()) {
            obras[i] = original.scaled(VENTANA_ANCHO, ARTE_ALTO, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
            siluetas[i] = hacerSilueta(obras[i]);
        }
    }

    lblTitulo = new QLabel(this);
    lblTitulo->setGeometry(30, ARTE_ALTO + 10, 640, 32);
    lblTitulo->setStyleSheet("QLabel { background: transparent; color: #00e5ff; font-size: 22px; font-weight: bold; }");

    lblProgreso = new QLabel(this);
    lblProgreso->setGeometry(470, ARTE_ALTO + 14, 320, 24);
    lblProgreso->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    lblProgreso->setStyleSheet("QLabel { background: transparent; color: #8a93b5; font-size: 12px; }");

    lblDescripcion = new QLabel(this);
    lblDescripcion->setGeometry(30, ARTE_ALTO + 46, 760, 60);
    lblDescripcion->setWordWrap(true);
    lblDescripcion->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    lblDescripcion->setStyleSheet("QLabel { background: transparent; color: #e8f6ff; font-size: 14px; }");

    lblPuntos = new QLabel(this);
    lblPuntos->setGeometry(0, VENTANA_ALTO - 40, VENTANA_ANCHO, 30);
    lblPuntos->setAlignment(Qt::AlignCenter);
    lblPuntos->setStyleSheet("QLabel { background: transparent; color: #00e5ff; font-size: 16px; }");

    btnAnterior = new QPushButton("‹", this);
    btnAnterior->setGeometry(14, 200, 48, 60);
    btnAnterior->setStyleSheet(estiloFlecha());
    SkinBoton::aplicarRegreso(btnAnterior);
    btnAnterior->setCursor(Qt::PointingHandCursor);
    btnAnterior->setFocusPolicy(Qt::NoFocus);

    btnSiguiente = new QPushButton("›", this);
    btnSiguiente->setGeometry(VENTANA_ANCHO - 62, 200, 48, 60);
    btnSiguiente->setStyleSheet(estiloFlecha());
    SkinBoton::aplicar(btnSiguiente);
    btnSiguiente->setCursor(Qt::PointingHandCursor);
    btnSiguiente->setFocusPolicy(Qt::NoFocus);

    btnVolver = new QPushButton("Volver al menú", this);
    btnVolver->setGeometry(30, VENTANA_ALTO - 44, 170, 34);
    btnVolver->setCursor(Qt::PointingHandCursor);
    btnVolver->setFocusPolicy(Qt::NoFocus);
    btnVolver->setStyleSheet(
        "QPushButton { background-color: rgba(0, 0, 0, 220); color: white; border: 2px solid #ff3c8e;"
        "  border-radius: 8px; font-size: 14px; font-weight: bold; }"
        "QPushButton:hover { background-color: #ff3c8e; }");

    SkinBoton::aplicarRegreso(btnVolver);

    connect(btnAnterior, &QPushButton::clicked, this, &GaleriaScreen::anterior);
    connect(btnSiguiente, &QPushButton::clicked, this, &GaleriaScreen::siguiente);
    connect(btnVolver, &QPushButton::clicked, this, &GaleriaScreen::volverClicked);

    mostrar(0);
}

// >>> REPISA DE DESBLOQUEO: la obra N se abre al superar el nivel N.
bool GaleriaScreen::desbloqueada(int indiceObra) const
{
    if (Config::DEV_MODO_DISPONIBLE && devModo) {
        return true;
    }
    return (indiceObra + 1) <= nivelesCompletados;
}

int GaleriaScreen::cuantasDesbloqueadas() const
{
    int total = 0;
    for (int i = 0; i < TOTAL_OBRAS; ++i) {
        if (desbloqueada(i)) {
            ++total;
        }
    }
    return total;
}

void GaleriaScreen::actualizar(int completados, bool dev)
{
    nivelesCompletados = completados;
    devModo = dev;
    mostrar(0);
    setFocus();
}

void GaleriaScreen::mostrar(int nuevo)
{
    if (nuevo < 0 || nuevo >= TOTAL_OBRAS) {
        return;
    }
    indice = nuevo;

    if (desbloqueada(indice)) {
        lblTitulo->setText(QString::fromUtf8(OBRAS[indice].titulo));
        lblDescripcion->setText(QString::fromUtf8(OBRAS[indice].descripcion));
    } else {
        lblTitulo->setText("Obra bloqueada");
        lblDescripcion->setText(QString("Supera el nivel %1 (%2) para revelar esta pieza.")
                                    .arg(indice + 1).arg(nombreDeNivel(indice + 1)));
    }

    lblProgreso->setText(QString("Obras desbloqueadas: %1 / %2").arg(cuantasDesbloqueadas()).arg(TOTAL_OBRAS));

    QString puntos;
    for (int i = 0; i < TOTAL_OBRAS; ++i) {
        if ((i == indice)) {
            puntos += QString::fromUtf8("●");
        } else {
            puntos += QString::fromUtf8("○");
        }
        if (i < TOTAL_OBRAS - 1) {
            puntos += "  ";
        }
    }
    lblPuntos->setText(puntos);

    btnAnterior->setEnabled(indice > 0);
    btnSiguiente->setEnabled(indice < TOTAL_OBRAS - 1);
    update();
}

void GaleriaScreen::siguiente() { mostrar(indice + 1); }
void GaleriaScreen::anterior()  { mostrar(indice - 1); }

void GaleriaScreen::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
    case Qt::Key_Right:
    case Qt::Key_D:
        siguiente();
        break;
    case Qt::Key_Left:
    case Qt::Key_A:
        anterior();
        break;
    case Qt::Key_Escape:
        emit volverClicked();
        break;
    default:
        QWidget::keyPressEvent(event);
    }
}

void GaleriaScreen::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    // Fondo de la zona de textos
    p.fillRect(rect(), QColor("#080b1e"));

    // Obra (completa) o silueta bloqueada
    const bool abierta = desbloqueada(indice);
    QPixmap arte = siluetas[indice];
    if (abierta) {
        arte = obras[indice];
    }
    if (!arte.isNull()) {
        p.drawPixmap(0, 0, arte);
    }

    // Degradado para que la obra se funda con el panel de texto
    QLinearGradient degradado(0, ARTE_ALTO - 70, 0, ARTE_ALTO);
    degradado.setColorAt(0.0, QColor(8, 11, 30, 0));
    degradado.setColorAt(1.0, QColor(8, 11, 30, 255));
    p.fillRect(0, ARTE_ALTO - 70, VENTANA_ANCHO, 70, degradado);

    // Linea de neon que separa la obra del texto
    p.setPen(QPen(QColor("#00e5ff"), 2));
    p.drawLine(0, ARTE_ALTO, VENTANA_ANCHO, ARTE_ALTO);

    // Candado sobre las obras bloqueadas
    if (!abierta) {
        const int cx = VENTANA_ANCHO / 2;
        const int cy = ARTE_ALTO / 2;
        p.setPen(QPen(QColor("#8a93b5"), 7, Qt::SolidLine, Qt::RoundCap));
        p.setBrush(Qt::NoBrush);
        p.drawArc(cx - 22, cy - 64, 44, 56, 0, 180 * 16);          // arco del candado
        p.setPen(QPen(QColor("#56607e"), 3));
        p.setBrush(QColor(20, 26, 60, 235));
        p.drawRoundedRect(cx - 38, cy - 38, 76, 60, 8, 8);         // cuerpo
        p.setPen(Qt::NoPen);
        p.setBrush(QColor("#8a93b5"));
        p.drawEllipse(QPoint(cx, cy - 14), 7, 7);                  // ojo de la cerradura
        p.drawRect(cx - 3, cy - 12, 6, 18);
    }
}
